# license:BSD-3-Clause
# copyright-holders:ArcRecomp
"""
Nom :         analysis.py
Description : analyse statique du programme d'un NEC V30 : les instructions qu'il exécute, trouvées sans trace depuis
              le RESET, les vecteurs d'interruption, les appels, les sauts, et les racines de symbols.txt
Version :     0.1.0
Créé :        09-12-2026
Modifié :     09-12-2026
Auteur :      ArcRecomp

Le profil du jeu (game_profile) donne CODE_ZONES (les zones de code, chacune avec son CS), RESET (PS:IP au RESET),
VECTORS (le nombre de vecteurs de la table en 0x00000) et CODE_POINTER_CS. symbols.txt donne les racines.

Une instruction est rangée par son adresse linéaire, avec le CS sous lequel elle s'exécute : l'IP qu'elle pousse et
les cibles de ses relatifs en dépendent. Le code est suivi :
- après une instruction normale, un branchement ou un appel : l'instruction suivante, dans le segment (l'IP fait le
  tour sur 16 bits) ;
- vers la cible d'un branchement, d'un saut ou d'un appel direct, proche ou lointain (le CS de la cible est celui du
  segment écrit) ;
- depuis chaque racine : le RESET, chaque vecteur de la table, chaque fonction (func), chaque cible de pointeur de
  code (code) et chaque mot des tables de pointeurs de code (pointeurs, lues dans la ROM).
Un saut ou un appel calculé (par registre ou mémoire) n'a pas de cible connue ici : ses cibles possibles sont les
racines. La traduction en fait des entrées ; un saut calculé vers une adresse qui n'en est pas une passe à
l'interpréteur de secours du runtime.
Une cible fixe hors des zones de code (de la RAM : Image Fight appelle le code que son 8751 écrit dans la DPRAM) n'est
pas suivie et n'est pas un problème : elle est notée dans outside, et la traduction y va par le runtime, donc par
l'interpréteur de secours, qui exécute ce qui est là au moment de l'appel.

Problèmes relevés (problems) : une instruction invalide, une instruction hors des zones de code (et hors du vecteur de
RESET), une adresse atteinte sous deux CS différents, deux instructions qui se chevauchent, une instruction dont MAME lit
un autre nombre d'octets que son désassembleur sans continuer à la suivante.

La longueur d'une instruction est celle que MAME exécute, celle du lift (lengths), et non celle du désassembleur :
BUSLOCK (F0) est une instruction à part pour le cœur NEC, et l'instruction qu'il précède est décodée à part, à
l'octet suivant (R2a : sans cela, l'analyse et le traducteur ne suivaient pas le même flot).

symbols.txt (load_symbols) : une ligne par symbole, « SEGMENT:DÉCALAGE GENRE NOM [ATTRIBUTS] », « # » commence un
commentaire :
  func        un début de fonction
  code        une cible de pointeur de code qui n'est pas un début de fonction
  pointeurs   une table de pointeurs de code : n=N (mots de 16 bits) cs=SSSS (le segment des décalages)
Les autres genres (pointe...) et les lignes qui ne commencent pas par SEGMENT:DÉCALAGE (var, table, struct, field,
param, comment...) sont pour la décompilation et sont ignorés ici.

Interface
- load_symbols(chemin) : la liste des Symbol.
- Analysis(image, symbols, profile).run() : instructions {linéaire: Instruction}, cs {linéaire: CS}, entries
  {linéaire: genre} (reset, vecteur, func, code, table, appel), calls {linéaire: cible} pour les appels directs,
  computed {linéaire: "call" | "jump"} pour les flots calculés, outside {linéaire: cible} pour les sauts et appels
  fixes hors des zones de code, vectors {numéro: linéaire}, problems.
"""
from dataclasses import dataclass

from . import disassembler as dis
from . import lift

MASK20 = 0xFFFFF


@dataclass
class Symbol:
    segment: int
    offset: int
    kind: str
    name: str
    attributes: dict

    @property
    def address(self):
        return ((self.segment << 4) + self.offset) & MASK20


def load_symbols(path):
    symbols = []
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        parts = line.split()
        if ":" not in parts[0]:
            continue    # (une ligne de noms pour le décompilateur : var, table, struct, field, param, comment...)
        if len(parts) < 3:
            raise SystemExit(f"{path.name}:{number} : « SEGMENT:DÉCALAGE GENRE NOM » attendu")
        segment, _, offset = parts[0].partition(":")
        attributes = {}
        for attribute in parts[3:]:
            key, _, value = attribute.partition("=")
            attributes[key] = value
        symbols.append(Symbol(int(segment, 16), int(offset, 16), parts[1], parts[2], attributes))
    return symbols


class Analysis:
    def __init__(self, image, symbols, profile):
        self.image = image
        self.mem = dis.FlatMemory(image)
        self.symbols = symbols
        self.zones = tuple(profile.CODE_ZONES)
        self.reset = tuple(profile.RESET)
        self.profile = profile
        self.executees = getattr(profile, "EXECUTEES", None)   # L5 : les adresses exécutées dans les scénarios (None : tout le code atteint)
        self.falls = {}             # avec EXECUTEES : {linéaire: suite} l'instruction dont la suite n'a jamais été exécutée
        self.vector_count = getattr(profile, "VECTORS", 256)
        self.cpu = getattr(profile, "CPU", "V30")              # « V30 », « V33 » ou « V35 » (L5)
        self.table = getattr(profile, "TABLE", None) if self.cpu == "V35" else None   # V35 : la table de déchiffrement (MF = 0)
        self.instructions = {}
        self.cs = {}
        self.entries = {}
        self.calls = {}
        self.computed = {}
        self.outside = {}           # les sauts et appels fixes hors des zones de code : {linéaire: cible}
        self.vectors = {}
        self.tables = {}
        self.problems = []
        self.starts = {}            # chaque octet d'instruction -> le début de son instruction
        self.lengths = {}           # la longueur que MAME exécute (celle du lift), par instruction

    def word(self, address):
        return self.mem.r16(address & MASK20)

    def in_code(self, address):
        reset = ((self.reset[0] << 4) + self.reset[1]) & MASK20
        if address == reset:
            return True
        if self.executees is not None and address not in self.executees:
            return False
        return any(start <= address < end for _, start, end in self.zones)

    def problem(self, address, message):
        self.problems.append((address, message))

    def add_entry(self, address, cs, kind, work):
        address &= MASK20
        self.entries.setdefault(address, kind)
        work.append((address, cs))

    def roots(self):
        work = []
        rs, rip = self.reset
        self.add_entry((rs << 4) + rip, rs, "reset", work)
        for vector in range(self.vector_count):
            if vector in getattr(self.profile, "VECTEURS_IGNORES", ()):     # un vecteur de la table que le jeu n'emploie pas
                continue
            offset, segment = self.word(4 * vector), self.word(4 * vector + 2)
            address = ((segment << 4) + offset) & MASK20
            self.vectors[vector] = address
            if self.in_code(address):
                self.add_entry(address, segment, "vecteur", work)
            elif self.executees is None:
                self.problem(address, f"vecteur {vector:02X} hors du code")
        for symbol in self.symbols:
            if symbol.kind in ("func", "code"):
                self.add_entry(symbol.address, symbol.segment, symbol.kind, work)
            elif symbol.kind == "pointeurs":
                count, cs = int(symbol.attributes["n"]), int(symbol.attributes["cs"], 16)
                targets = []
                for index in range(count):
                    target = ((cs << 4) + self.word(symbol.address + 2 * index)) & MASK20
                    targets.append(target)
                    self.add_entry(target, cs, "table", work)
                self.tables[symbol.address] = (cs, targets)
        return work

    def run(self):
        work = self.roots()
        while work:
            address, cs = work.pop()
            address &= MASK20
            known = self.cs.get(address)
            if known is not None:
                if known != cs:
                    self.problem(address, f"atteinte sous CS {known:04X} et {cs:04X}")
                continue
            if not self.in_code(address):
                self.problem(address, f"hors des zones de code (CS {cs:04X})")
                continue
            instruction = dis.decode(self.mem, address, cs, cpu=self.cpu, table=self.table)
            self.instructions[address] = instruction
            self.cs[address] = cs
            if instruction.flow == dis.FLOW_INVALID:
                self.problem(address, f"instruction invalide : {instruction.text}")
                continue
            # la longueur qui fait foi est celle que le cœur de MAME exécute, celle du lift (v30/lift.py) : elle diffère
            # de celle du désassembleur pour BUSLOCK (F0), que MAME exécute comme une instruction à part, et pour
            # quelques opcodes exotiques ; le traducteur suit la même (translate.py, following)
            length = lift.lift(self.mem, address, cs, decode=False, cpu=self.cpu, table=self.table).length
            self.lengths[address] = length
            ip = (address - (cs << 4)) & 0xFFFF
            following = ((cs << 4) + ((ip + length) & 0xFFFF)) & MASK20
            flow = instruction.flow
            if length != instruction.length:
                if lift.lift(self.mem, address, cs, decode=False, cpu=self.cpu, table=self.table).control.kind != "next":
                    self.problem(address, f"MAME lit {length} octets, le désassembleur {instruction.length} : "
                                          f"{instruction.text}")
                    continue
                flow = dis.FLOW_NORMAL      # (BUSLOCK : l'instruction qu'il préfixe est la suivante, à part)
            if flow in (dis.FLOW_NORMAL, dis.FLOW_BRANCH, dis.FLOW_CALL):
                if self.executees is not None and not self.in_code(following):
                    self.falls[address] = following      # la suite n'a jamais été exécutée : le traducteur y passe par le runtime
                else:
                    work.append((following, cs))
            if flow in (dis.FLOW_BRANCH, dis.FLOW_JUMP, dis.FLOW_CALL):
                if instruction.target is not None and not self.in_code(instruction.target):
                    self.outside[address] = instruction.target
                elif instruction.target is not None:
                    work.append((instruction.target, instruction.target_cs))
                    if flow == dis.FLOW_CALL:
                        self.calls[address] = instruction.target
                        self.entries.setdefault(instruction.target, "appel")
                else:
                    self.computed[address] = "call" if flow == dis.FLOW_CALL else "jump"
        for address in sorted(self.instructions):
            for byte in range(address, address + self.lengths.get(address, self.instructions[address].length)):
                other = self.starts.setdefault(byte & MASK20, address)
                if other != address:
                    self.problem(address, f"chevauche l'instruction en {other:05X}")
                    break
        return self
