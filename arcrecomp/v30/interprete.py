# license:BSD-3-Clause
# copyright-holders:ArcRecomp
"""
Nom :         interprete.py
Description : écrit l'interpréteur V30 de secours (irem-m72 : src/v30_formes.inc) depuis le lift (v30/lift.py), en
              mode « gabarit » : une fonction C par forme d'instruction, ses octets de déplacement et d'immédiat lus à
              l'exécution
Version :     0.1.0
Créé :        10-12-2026
Modifié :     10-12-2026
Auteur :      ArcRecomp

Usage : python3 -I v30/interprete.py [SORTIE]          (par défaut ~/ArcRecomp/irem-m72/src/v30_formes.inc)
        python3 -I v30/interprete.py --verifier [SORTIE]  (rend 1 si le fichier n'est plus celui que le lift donne)

Le principe (docs/arcrecomp/NOTE-INTERPRETE.md). Le traducteur écrit le C d'une instruction dont il connaît les
octets ; l'interpréteur a besoin du C de chaque *forme* : l'opcode (et le second octet de 0F), et du ModRM ce dont la
structure de l'IR dépend. Le lift est lancé sur un gabarit : les octets de la forme sont des nombres, les autres des
valeurs symboliques (Expr : un texte C qui lit l'octet à l'exécution, dans vi.o[]). Ce que le lift calcule sur elles en
Python (masques, sommes, extension de signe) devient une expression C ; ce qu'il en *décide* (un test, une clé de
table) lève Structurel, qui dit quel champ il faut fixer :
- un octet de valeur juste après l'opcode : c'est un ModRM ;
- le champ mod du ModRM est toujours fixé ; rm et reg le sont seulement quand le lift en décide (rm de l'adresse
  effective, reg des groupes 80-83, C0-C1, D0-D3, F6-F7, FE-FF...). Sinon un registre choisi par reg ou rm est lu et
  écrit par son numéro à l'exécution (v30i_r16, v30i_r8, v30i_ecrire16, v30i_ecrire8).
Les formes au C identique sont fusionnées. Hors des formes, le runtime (irem-m72/src/v30.c) fait lui-même ce qui ne
tient pas dans un gabarit : les préfixes de segment et de répétition (et la chaîne répétée, par les fonctions de
chaînes écrites ici comme celles du traducteur), PREPARE (sa boucle d'affichage), le pas à pas (BRK), la file de
préchargement, la frontière et les passages de main avec le code traduit.

Ce qui est écrit pour chaque forme, dans l'ordre du lift : ses instructions, chaque CLK à sa place (V30_CYCLES_G :
icount et v30.cur), ses effets ; puis sa suite (vi.cible). Une table de formes donne, pour chacune, sa fonction, sa
longueur (octets lus à partir de l'opcode) et ses drapeaux : lit la mémoire (v30.ip est alors posé avant, comme le
traducteur le fait), vide la file (CHANGE_PC), protège la frontière qui suit (MOV vers un registre de segment, POP SS,
BUSLOCK), sa suite (suivante, saut, appel, retour, HALT).

Le C écrit ne vient d'aucune ROM : seulement du lift. Il est versionné avec irem-m72, et --verifier dit s'il faut le
réécrire après un changement du lift.
"""
import sys
from pathlib import Path

from v60 import ir

from . import emit_c
from . import lift
from . import chaines_c

SORTIE = Path.home() / "ArcRecomp" / "irem-m72" / "src" / "v30_formes.inc"
CPU = "V30"                    # « V30 » (irem-m72), « V33 » ou « V35 » (irem-m92, L5d : --cpu) : les colonnes de cycles et les opcodes du lift
OCTETS_DE_VALEUR = 6           # au plus : un déplacement de 16 bits et un immédiat de 16 bits, ou CALL seg:off
# ce que le runtime fait lui-même (préfixes, répétitions, 0F, PREPARE)
HORS_FORMES = set(lift.SEGMENT_PREFIXES) | set(lift.REPEATS) | {0x0F, 0xC8}
PROTEGEANTES = {0x8E, 0x17, 0xF0}
VIDANTES = set(range(0x70, 0x80)) | {0x9A, 0xC2, 0xC3, 0xCA, 0xCB, 0xCF, 0xE8, 0xE9, 0xEA}
VIDANTES_FF = {2, 3, 4, 5}
SUITES = {"next": "V30I_SUIVANTE", "goto": "V30I_SAUT", "branch": "V30I_SAUT", "jump": "V30I_SAUT",
          "call": "V30I_APPEL", "return": "V30I_RETOUR", "halt": "V30I_HALTE"}


class Structurel(Exception):
    """Le lift décide quelque chose d'une valeur symbolique : 'champs' dit de quoi elle dépend."""

    def __init__(self, champs):
        super().__init__(", ".join(sorted(champs)))
        self.champs = frozenset(champs)


def _texte(valeur):
    if isinstance(valeur, Expr):
        return valeur.texte, valeur.champs
    if isinstance(valeur, int):
        return f"0x{valeur & 0xFFFFFFFF:X}u", frozenset()
    raise TypeError(f"pas une valeur : {valeur!r}")


class Expr(lift.Symbolique):
    """Un entier connu à l'exécution : un texte C de type uint32_t (le calcul de Python modulo 2^32), et les champs du
    gabarit dont il dépend. Ce qui en décide quelque chose en Python lève Structurel."""

    def __init__(self, texte, champs, signe=False):
        self.texte = texte
        self.champs = frozenset(champs)
        self.signe = signe              # peut valoir moins de 0 en Python : pas de décalage à droite

    def _op(self, autre, symbole, inverse=False):
        if not isinstance(autre, (Expr, int)):
            return NotImplemented
        texte, champs = _texte(autre)
        a, b = (texte, self.texte) if inverse else (self.texte, texte)
        signe = self.signe or (isinstance(autre, Expr) and autre.signe) or (isinstance(autre, int) and autre < 0)
        return Expr(f"({a} {symbole} {b})", self.champs | champs, signe)

    def __add__(self, autre):
        return self._op(autre, "+")

    def __radd__(self, autre):
        return self._op(autre, "+", True)

    def __sub__(self, autre):
        return self._op(autre, "-")

    def __rsub__(self, autre):
        return self._op(autre, "-", True)

    def __mul__(self, autre):
        return self._op(autre, "*")

    def __rmul__(self, autre):
        return self._op(autre, "*", True)

    def __and__(self, autre):
        resultat = self._op(autre, "&")
        if isinstance(autre, int) and autre >= 0:
            resultat.signe = False      # un masque positif rend la valeur positive, en Python comme en C
        return resultat

    def __rand__(self, autre):
        return self.__and__(autre)

    def __or__(self, autre):
        return self._op(autre, "|")

    def __ror__(self, autre):
        return self._op(autre, "|", True)

    def __xor__(self, autre):
        return self._op(autre, "^")

    def __rxor__(self, autre):
        return self._op(autre, "^", True)

    def __lshift__(self, nombre):
        if not isinstance(nombre, int):
            raise Structurel(self.champs | _texte(nombre)[1])
        return Expr(f"({self.texte} << {nombre}u)", self.champs, self.signe)

    def __rshift__(self, nombre):
        if not isinstance(nombre, int) or self.signe:
            raise Structurel(self.champs)
        return Expr(f"({self.texte} >> {nombre}u)", self.champs)

    def __neg__(self):
        return Expr(f"(0u - {self.texte})", self.champs, True)

    def _decide(self, *arguments):
        champs = set(self.champs)
        for argument in arguments:
            if isinstance(argument, Expr):
                champs |= argument.champs
        raise Structurel(champs)

    __bool__ = __index__ = __int__ = __hash__ = _decide
    __eq__ = __ne__ = __lt__ = __le__ = __gt__ = __ge__ = _decide

    def __format__(self, specification):
        self._decide()

    # ---- pour le lift (lift.Symbolique) ----

    def noeud(self, bits):
        """La valeur coupée à 'bits' bits, comme un nœud de l'IR (un Temp dont le nom est le texte C)."""
        if bits >= 32:
            return ir.Temp(f"((uint32_t)({self.texte}))", 32)
        return ir.Temp(f"(({self.texte}) & 0x{(1 << bits) - 1:X}u)", bits)

    def signe8(self):
        """signed8 : l'octet étendu par son signe (un nombre négatif de Python, modulo 2^32 en C)."""
        return Expr(f"(((({self.texte}) & 0xFFu) ^ 0x80u) - 0x80u)", self.champs, True)

    def registre16(self):
        return ir.op("helper:r16", (self.noeud(8),), 16)

    def registre8(self):
        return ir.op("helper:r8", (self.noeud(8),), 8)


class _ModrmHaut:
    """modrm >> 3 : seul « & 7 » (le champ reg) est permis."""

    def __init__(self, modrm):
        self.modrm = modrm

    def __and__(self, masque):
        if masque != 7:
            raise Structurel({"modrm"})
        if self.modrm.reg is not None:
            return self.modrm.reg
        return Expr("(((uint32_t)vi.modrm >> 3) & 7u)", {"reg"})

    def __getattr__(self, nom):
        raise Structurel({"modrm"})


class Modrm:
    """Un ModRM dont mod est connu, et reg et rm connus ou non (None). rm vaut aussi « pas6 » : inconnu, mais pas 6
    (mod 0 : rm 6 est l'adresse directe, qui lit un déplacement de 16 bits)."""

    def __init__(self, mod, reg=None, rm=None):
        self.mod, self.reg, self.rm = mod, reg, rm

    def __rshift__(self, nombre):
        if nombre == 6:
            return self.mod
        if nombre == 3:
            return _ModrmHaut(self)
        raise Structurel({"modrm"})

    def __and__(self, masque):
        if masque != 7:
            raise Structurel({"modrm"})
        if isinstance(self.rm, int):
            return self.rm
        return Expr("((uint32_t)vi.modrm & 7u)", {"rm"})

    def __ge__(self, valeur):
        if valeur != 0xC0:
            raise Structurel({"modrm"})
        return self.mod == 3

    def __lt__(self, valeur):
        if valeur != 0xC0:
            raise Structurel({"modrm"})
        return self.mod != 3

    def _decide(self, *arguments):
        raise Structurel({"modrm"})

    __bool__ = __index__ = __int__ = __hash__ = __eq__ = __ne__ = __gt__ = __le__ = _decide
    __add__ = __radd__ = __or__ = __ror__ = __xor__ = __lshift__ = _decide

    def __format__(self, specification):
        raise Structurel({"modrm"})

    def couvre(self, octet):
        """Vrai si l'octet de ModRM 'octet' est de cette forme."""
        if octet >> 6 != self.mod or (self.reg is not None and (octet >> 3) & 7 != self.reg):
            return False
        rm = octet & 7
        return self.rm is None or (self.rm == "pas6" and rm != 6) or self.rm == rm


class Gabarit(lift.Lifter):
    """Le lift d'une forme : les octets lus sont pris dans 'positions' (des nombres, un Modrm, puis des Expr) ; IP et
    PS sont ceux de l'exécution ; une adresse effective est notée dans v30.ea (m_EA, pour helper:last_ea) ; la base
    par défaut de DS0 et SS est celle du préfixe s'il y en a un (vi.prefixe, vi.base), décidé à l'exécution."""

    def __init__(self, positions):
        super().__init__(None, 0, 0, prefix="t", cpu=CPU)       # (V35 : les opcodes des formes sont ceux déjà déchiffrés)
        self.positions = positions
        self.cs = Expr("(uint32_t)v30.ps", {"ps"})
        self.ip = Expr("(uint32_t)vi.ipo", {"ip"})
        self.start_ip = self.ip

    def fetch(self):
        if self.length >= len(self.positions):
            raise Structurel({"longueur"})
        value = self.positions[self.length]
        self.ip = (self.ip + 1) & 0xFFFF
        self.length += 1
        return value

    def default_base(self, segment):
        if segment in (lift.DS0, lift.SS):
            return lift.select(ir.Temp("((uint32_t)vi.prefixe)", 1), ir.Temp("vi.base", 32),
                               lift.segment_base(segment))
        return lift.segment_base(segment)

    def compute_ea(self, modrm):
        """s_GetEA[modrm]. Avec rm connu, celui du lift ; sinon (mod 1 et 2, ou mod 0 et rm qui n'est pas 6) le même
        calcul, les registres et le segment par défaut choisis par rm à l'exécution (v30i_eo, v30i_base)."""
        if isinstance(modrm.rm, int):
            ea = super().compute_ea(modrm)
        else:
            if modrm.mod == 0 and modrm.rm is None:
                raise Structurel({"rm6"})
            rm = (modrm & 7).noeud(8)
            offset = ir.op("helper:eo", (rm,), 16)
            if modrm.mod == 1:
                offset = lift.op("add", offset, lift.c16(lift.signed8(self.fetch()) & 0xFFFF))
            elif modrm.mod == 2:
                offset = lift.op("add", offset, lift.c16(self.fetchword()))
            self.eo = offset
            self.ea = self.temp(lift.op("add", ir.op("helper:base", (rm,), 32), ir.zext(offset, 32)), "ea")
            ea = self.ea
        self.effect("note_ea", ea)
        return ea

    def read8(self, number):
        if isinstance(number, Expr):
            return number.registre8()
        return super().read8(number)

    def write8(self, number, value):
        if isinstance(number, Expr):
            self.effect("r8", number.noeud(8), value)
            return
        super().write8(number, value)

    def write16(self, index, value):
        if isinstance(index, Expr):
            self.effect("r16", index.noeud(8), value)
            return
        super().write16(index, value)


def valeurs():
    return [Expr(f"(uint32_t)vi.o[{k}]", {f"o{k}"}) for k in range(OCTETS_DE_VALEUR)]


def gabarit(structure):
    """Le lift d'une forme ; lève Structurel si elle n'est pas assez fixée."""
    lifter = Gabarit(list(structure) + valeurs())
    lifter.dispatch(lifter.fetch())
    return lifter


class Printer(emit_c.Printer):
    """emit_c.Printer, plus les registres choisis à l'exécution et m_EA."""

    def operator(self, node):
        if node.name == "helper:r16":
            return f"v30i_r16({self.expr(node.args[0])})"
        if node.name == "helper:r8":
            return f"v30i_r8({self.expr(node.args[0])})"
        if node.name == "helper:last_ea":
            return "v30.ea"
        if node.name == "helper:eo":
            return f"v30i_eo({self.expr(node.args[0])})"
        if node.name == "helper:base":
            return f"v30i_base({self.expr(node.args[0])})"
        return super().operator(node)


def effet(statement, printer):
    name, args = statement.name, statement.args
    values = [printer.expr(arg) for arg in args]
    if name == "port_in":
        if args[1].value == 8:
            return f"v30.aw = (uint16_t)((v30.aw & 0xFF00u) | V30_ENTREE8({values[0]}));"
        return f"v30.aw = V30_ENTREE16({values[0]});"
    if name == "port_out":
        return f"V30_SORTIE{args[1].bits}({values[0]}, {values[1]});"
    if name == "port_in_memory":
        bits = args[2].value
        return f"V30_ECRIRE{bits}({values[1]}, (uint{bits}_t)V30_ENTREE{bits}({values[0]}));"
    if name == "store_if":
        bits = args[2].bits
        return f"if ({values[0]}) V30_ECRIRE{bits}({values[1]}, (uint{bits}_t)({values[2]}));"
    if name == "interrupt":
        return f"if ({values[0]}) v30i_interruption((uint8_t)({values[1]}), (uint16_t)({values[2]}));"
    if name == "brkem":
        return f"v30i_brkem((uint8_t)({values[0]}), (uint16_t)({values[1]}));"
    if name == "interrupt_mode":
        return f"v30i_interruption_mode((uint8_t)({values[0]}), (uint16_t)({values[1]}), {values[2]});"
    if name == "fint":
        return "v30_fint();"
    if name == "brkxa":
        return "v30_fatal(\"BRKXA (mode XA du V33) non modélisé en %04X:%04X\", v30.ps, v30.ip);"
    if name == "trap":
        return "vi.pas_a_pas = 1;"
    if name == "halt":
        return "v30_halte();"
    if name in ("add4s", "sub4s", "cmp4s"):
        return f"v30_{name}({values[0]});"
    if name == "ins":
        return f"v30i_ins({values[0]}, {values[1]});"
    if name == "ext":
        return f"v30i_ext({values[0]}, {values[1]}, {values[2]});"
    if name == "note_ea":
        return f"v30.ea = {values[0]};"
    if name == "r16":
        return f"v30i_ecrire16({values[0]}, (uint16_t)({values[1]}));"
    if name == "r8":
        return f"v30i_ecrire8({values[0]}, (uint8_t)({values[1]}));"
    raise emit_c.Unsupported(f"effet {name} dans une forme")


def corps(lifter):
    """Les lignes C d'une forme : ses instructions, ses CLK à leur place, sa suite."""
    printer = Printer()
    if getattr(lifter, "non_modelise", None):
        return [f"v30_fatal(\"{lifter.non_modelise} : non modélisé en %04X:%04X\", v30.ps, v30.ip);"]
    statements = lifter.statements
    clocks = list(zip(lifter.clock_marks, lifter.clocks))
    lines = []
    for index, statement in enumerate(statements):
        for mark, clock in clocks:
            if mark == index:
                lines.append(f"V30_CYCLES_G({printer.expr(clock)});")
        if isinstance(statement, ir.Effect):
            lines.append(effet(statement, printer))
        else:
            lines.append(printer.statement(statement))
    for mark, clock in clocks:
        if mark == len(statements):
            lines.append(f"V30_CYCLES_G({printer.expr(clock)});")
    control = lifter.control
    if control.kind == "branch":
        lines.append(f"vi.cible = (uint16_t)(({printer.expr(control.condition)}) ? {printer.expr(control.ip)} : "
                     f"{printer.expr(lift.c16(lifter.next_ip))});")
    elif control.kind in ("goto", "jump", "call", "return"):
        lines.append(f"vi.cible = (uint16_t)({printer.expr(control.ip)});")
    elif control.kind not in ("next", "halt"):
        raise emit_c.Unsupported(f"suite {control.kind}")
    # les temporaires jamais relus (une lecture dont seule l'adresse compte : FPO1, groupes sans effet)
    texte = "\n".join(lines)
    for statement in statements:
        if isinstance(statement, ir.SetTemp):
            name = statement.temp.name
            if texte.count(name) == 1 and not any(name + c in texte for c in "0123456789"):
                lines.append(f"(void){name};")
    return lines


def drapeaux(lifter, opcode):
    """Les drapeaux de la table des formes (irem-m72/src/v30.c)."""
    reads = chaines_c.reads_memory(lifter)
    if opcode == 0xFF:
        empties = lifter.positions[1].reg in VIDANTES_FF
    else:
        empties = opcode in VIDANTES
    protecting = opcode in PROTEGEANTES and lifter.control.kind == "next"
    texte = [SUITES[lifter.control.kind]]
    if reads:
        texte.append("V30I_LIT")
    if empties:
        texte.append("V30I_VIDE")
    if protecting:
        texte.append("V30I_PROTEGE")
    return " | ".join(texte)


def formes_de(structure):
    """Les formes d'un opcode (structure : ses octets fixes, [b] ou [0x0F, s]) : [(motif ModRM ou None, lifter)]."""
    try:
        return [(None, gabarit(structure))]
    except Structurel as decision:
        if "o0" not in decision.champs:
            raise
    resultat = []
    travail = [Modrm(mod) for mod in range(4)]
    while travail:
        modrm = travail.pop()
        try:
            lifter = gabarit(list(structure) + [modrm])
        except Structurel as decision:
            if decision.champs - {"rm", "rm6", "reg"}:
                raise Structurel(decision.champs | {f"opcode {structure}"}) from None
            if "reg" in decision.champs and modrm.reg is None:
                champ, choix = "reg", range(8)
            elif "rm6" in decision.champs and modrm.rm is None:
                champ, choix = "rm", (6, "pas6")
            elif "rm" in decision.champs and not isinstance(modrm.rm, int):
                champ, choix = "rm", [rm for rm in range(8) if modrm.rm is None or rm != 6]
            else:
                raise Structurel(decision.champs | {f"opcode {structure} (déjà fixé)"}) from None
            for valeur in choix:
                fixe = Modrm(modrm.mod, modrm.reg, modrm.rm)
                setattr(fixe, champ, valeur)
                travail.append(fixe)
            continue
        resultat.append((modrm, lifter))
    return resultat


def ecrire():
    """Le texte de v30_formes.inc."""
    formes = []             # (texte du corps, longueur, drapeaux)
    index = {}
    lignes_tables = []

    def forme(lifter, opcode):
        lines = corps(lifter)
        cle = ("\n".join(lines), lifter.length, drapeaux(lifter, opcode))
        if cle not in index:
            index[cle] = len(formes)
            formes.append(cle)
        return index[cle]

    tables_modrm = []
    opcodes = {}
    for prefixe, intervalle in (((), range(256)), ((0x0F,), range(256))):
        table = []
        for code in intervalle:
            if not prefixe and code in HORS_FORMES:
                table.append("V30I_HORS")
                continue
            structure = list(prefixe) + [code]
            opcode = structure[0] if not prefixe else 0x0F00 | code
            trouvees = formes_de(structure)
            if trouvees[0][0] is None:
                table.append(str(forme(trouvees[0][1], code if not prefixe else opcode)))
                continue
            selon = [None] * 256
            for modrm, lifter in trouvees:
                for octet in range(256):
                    if modrm.couvre(octet):
                        if selon[octet] is not None:
                            raise SystemExit(f"{structure} : ModRM {octet:02X} couvert deux fois")
                        selon[octet] = forme(lifter, code if not prefixe else opcode)
            if None in selon:
                raise SystemExit(f"{structure} : ModRM {selon.index(None):02X} sans forme")
            table.append(f"V30I_MODRM | {len(tables_modrm)}")
            tables_modrm.append(selon)
        opcodes[prefixe] = table

    lignes = [
        "/*",
        " * irem-m72 : les formes de l'interpréteur V30 de secours, écrites par arcrecomp/v30/interprete.py depuis le lift",
        " * (v30/lift.py) en mode gabarit. Ne pas modifier à la main : relancer le générateur (et --verifier).",
        " * Inclus par src/v30.c, qui définit vi, V30I_* et les fonctions v30i_*. Aucun octet de ROM ici.",
        " */",
        "",
    ]
    for numero, (texte, _, _) in enumerate(formes):
        lignes.append(f"static void v30i_f{numero}(void)")
        lignes.append("{")
        lignes += [f"\t{ligne}" for ligne in texte.split("\n") if ligne]
        lignes.append("}")
        lignes.append("")
    lignes.append(f"#define V30I_NOMBRE_FORMES {len(formes)}")
    lignes.append("static const v30i_forme V30I_FORMES[V30I_NOMBRE_FORMES] = {")
    for numero, (_, longueur, drapeaux_) in enumerate(formes):
        lignes.append(f"\t{{ v30i_f{numero}, {longueur}, {drapeaux_} }},")
    lignes.append("};")
    lignes.append("")
    for nom, prefixe in (("V30I_OPCODES", ()), ("V30I_OPCODES_0F", (0x0F,))):
        lignes.append(f"static const uint16_t {nom}[256] = {{")
        table = opcodes[prefixe]
        for debut in range(0, 256, 8):
            lignes.append("\t" + ", ".join(table[debut:debut + 8]) + ",")
        lignes.append("};")
        lignes.append("")
    lignes.append(f"static const uint16_t V30I_SELON_MODRM[{len(tables_modrm)}][256] = {{")
    for selon in tables_modrm:
        lignes.append("\t{")
        for debut in range(0, 256, 16):
            lignes.append("\t\t" + ", ".join(str(valeur) for valeur in selon[debut:debut + 16]) + ",")
        lignes.append("\t},")
    lignes.append("};")
    lignes.append("")
    # les chaînes répétées : les mêmes fonctions que celles du traducteur (translate.string_function), sous un autre
    # nom, pour les 4 répétitions et les 14 chaînes ; une table par (répétition, opcode)
    lignes.append("/* les chaînes répétées (do_repnc, do_repc, do_repne, do_repe), comme les écrit le traducteur */")
    nombres = {}
    for rep in sorted(lift.REPEATS):
        for opcode in sorted(lift.STRINGS):
            lignes.append("static " + chaines_c.string_function(rep, opcode, nom="v30i_rep", cpu=CPU))
            lignes.append("")
            nombres[(rep, opcode)] = f"v30i_rep_{rep:02X}_{opcode:02X}"
    lignes.append("static int (*const V30I_CHAINES[4][256])(uint32_t) = {")
    for rep in (0xF2, 0xF3, 0x64, 0x65):
        cellules = [nombres.get((rep, opcode), "NULL") for opcode in range(256)]
        lignes.append("\t{ " + ", ".join(cellules) + " },")
    lignes.append("};")
    return "\n".join(lignes) + "\n", len(formes), len(tables_modrm)


def main(arguments):
    global CPU
    verifier = "--verifier" in arguments
    arguments = [argument for argument in arguments if argument != "--verifier"]
    if "--cpu" in arguments:
        position = arguments.index("--cpu")
        CPU = arguments[position + 1]
        del arguments[position:position + 2]
    sortie = Path(arguments[0]).expanduser() if arguments else SORTIE
    texte, nombre, tables = ecrire()
    if verifier:
        if not sortie.exists() or sortie.read_text(encoding="utf-8") != texte:
            print(f"{sortie} n'est pas celui que le lift donne : relancer v30/interprete.py")
            return 1
        print(f"{sortie} : à jour ({nombre} formes, {tables} tables de ModRM)")
        return 0
    sortie.write_text(texte, encoding="utf-8")
    print(f"{sortie} : {nombre} formes, {tables} tables de ModRM, {texte.count(chr(10))} lignes")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
