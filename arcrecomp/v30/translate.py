# license:BSD-3-Clause
# copyright-holders:ArcRecomp
"""
Nom :         translate.py
Description : traduit le programme d'un NEC V30 en C, une fonction C par fonction du jeu et une instruction à la
              fois, au cycle près du cœur NEC de MAME 0.289 (phase P5 d'ArcRecomp)
Version :     0.1.0
Créé :        09-12-2026
Modifié :     09-12-2026
Auteur :      ArcRecomp (sur le modèle de m68000/translate.py de la branche timing-model de DoDonPachi)

Usage : python3 -I tools/recompile.py [DOSSIER_OU_ZIP_DES_ROM] [--sortie DOSSIER]
        (le recompile.py du noyau lance celui-ci quand le profil du jeu dit TRANSLATOR = "v30.translate")
Écrit dans build/generated/ (ou --sortie) : programme.h, programme_NN.c, chaines.c et entrees.c. Rien de ce qui est
écrit ne se redistribue : c'est le code du jeu, traduit depuis la ROM de l'utilisateur.

Le programme est celui que trouve l'analyse statique (v30/analysis.py : le RESET, les vecteurs, les appels, et les
racines de symbols.txt ; aucune trace). Une fonction C commence à chaque entrée : le RESET, chaque gestionnaire de
vecteur, chaque fonction de symbols.txt, chaque cible d'appel direct, chaque cible de pointeur de code (immédiate ou
table) ; son corps est le code qu'elle atteint sans passer par une autre entrée. Chaque instruction devient le C de
son IR (v30/lift.py, écrit par v30/emit_c.py), dans l'ordre de MAME, ses cycles (CLK) à leur place parmi ses accès ;
le runtime (irem-m72 : include/irem/v30.h, src/v30.c) fait le reste :
- la file de préchargement (do_prefetch) à la fin de chaque instruction : V30_FILE, ou V30_FILE_VIDE pour celles qui
  la vident (CHANGE_PC : sauts, appels, retours, et les Bcc, qui la vident pris ou non) ;
- la frontière avant l'instruction suivante, comme la boucle d'execute_run : si le budget est épuisé, la carte passe
  la main au reste de la machine (Z80, minuteurs) et rend un nouveau budget ; puis une interruption demandée est
  prise si IE le permet. Sans budget épuisé, la demande ne peut avoir changé que si IE vient de passer à 1 (EI, POP
  PSW, RETI) ou si la frontière d'avant était protégée : V30_VERIFIER regarde alors aussi la demande. Après un MOV
  vers un registre de segment, un POP SS ou un BUSLOCK (m_no_interrupt), la frontière est protégée : V30_PROTEGEE
  rend la main si le budget est épuisé, mais ne prend aucune interruption ;
- une interruption est un appel imbriqué : PSW, PS et IP poussés dans la RAM, le C du gestionnaire appelé ; son RETI
  revient à la frontière, qu'il a déjà traitée ;
- un appel pousse la vraie adresse de retour (l'IR le fait) et appelle le C de la cible ; au retour, l'appelant
  regarde où le RET est allé (v30.ip, v30.ps) : à l'adresse attendue, il continue ; ailleurs, il rend la main à son
  propre appelant, jusqu'à la fonction qui attend cette adresse, ou jusqu'au runtime qui appelle l'entrée de cette
  adresse (et sinon s'arrête sur une erreur qui la donne) ;
- un saut ou un appel calculé passe par le runtime (v30_sauter, v30_appeler), qui cherche l'entrée de l'adresse :
  une adresse sans entrée passe à l'interpréteur de secours (ou, avec v30.sans_interprete, est une erreur fatale) ;
  un saut ou un appel fixe vers une adresse hors des zones de code (analysis.outside : de la RAM) y passe aussi ;
- une chaîne répétée (REP) est une fonction de chaines.c, écrite depuis l'IR d'un tour (lift.string_handler) : le
  budget est regardé après chaque tour, comme do_rep* ; coupée, l'instruction rend la main (v30_coupure), puis
  reprend en payant 2 cycles, ou recommence à son début si une interruption a été prise entre-temps.

Pour éprouver l'interpréteur de secours (src/v30.c d'irem-m72), --retirer POURCENT:GRAINE (ou --retirer tout) retire
une part des fonctions, tirée au hasard : chacune n'est plus qu'un appel à l'interpréteur à son adresse
(v30_interpreter), et sort de la table des entrées ; le reste du programme est écrit comme sans l'option.

Le même C se compile aussi en mode sans temps (phase P6, V30_SANS_TEMPS, la référence du C lisible) : les macros des
cycles, de la file, des frontières et du budget des chaînes (V30_BUDGET) n'y font rien, et chaque point d'attente du
profil (WAITS : {instruction: où elle va quand le programme attend}) est écrit V30_ATTENTE(frontière, ip) : la même
frontière en mode exact, l'attente de la prochaine interruption (v30_attendre) sans temps.

Les points de reprise (F2, la sauvegarde sur disque) : juste après chaque V30_ATTENTE, V30_REPRISE(ip, destination)
offre l'état à l'hôte ; la fonction qui porte la destination commence par un saut à son étiquette quand
v30_reprise_cible la nomme, et la table programme_reprises (entrees.c) la donne à v30_reprendre. Rien d'autre ne change
dans le C.
"""
import random
import sys
from pathlib import Path

import game_profile  # noqa: E402  (le jeu : sa racine, ses ROM, son profil)

from v60 import ir

from . import analysis
from . import chaines_c
from . import disassembler as dis
from . import emit_c
from . import lift

ROOT = game_profile.ROOT
CPU = getattr(game_profile, "CPU", "V30")            # « V30 », « V33 » ou « V35 » (L5)
TABLE = getattr(game_profile, "TABLE", None) if CPU == "V35" else None
FUNCTIONS_PER_FILE = 60
# les instructions qui interdisent l'interruption avant l'instruction suivante (m_no_interrupt = 1)
PROTECTING = {0x8E, 0x17, 0xF0}
# les opcodes qui vident la file (CHANGE_PC ou EMPTY_PREfetch) ; FF selon son champ reg
EMPTYING = set(range(0x70, 0x80)) | {0x9A, 0xC2, 0xC3, 0xCA, 0xCB, 0xCF, 0xE8, 0xE9, 0xEA}
EMPTYING_FF = {2, 3, 4, 5}
REP_NAMES = chaines_c.REP_NAMES
C_RESERVED = {"main", "exit", "abs", "time", "rand", "free", "malloc", "signal", "reset"}

HEADER = f"""/*
 * Écrit par tools/recompile.py (tools/core/v30/translate.py) depuis la ROM de l'utilisateur. Ne pas redistribuer.
 * {game_profile.ROM_SET_TITLE} : le programme du {game_profile.CPU} traduit en C, au cycle près du cœur NEC de MAME.
 */
"""

Unsupported = emit_c.Unsupported


def hex5(address):
    return f"{address:05X}"


class Program:
    """Le programme analysé, découpé en fonctions prêtes à écrire en C."""

    def __init__(self, image, symbols):
        self.image = image
        self.mem = dis.FlatMemory(image)
        self.analysis = analysis.Analysis(image, symbols, game_profile).run()
        if self.analysis.problems:
            raise SystemExit(f"l'analyse n'est pas propre : {self.analysis.problems[:5]}")
        self.instructions = self.analysis.instructions
        self.cs = self.analysis.cs
        self.entries = set(self.analysis.entries)
        self.outside = dict(self.analysis.outside)
        self.falls = dict(self.analysis.falls)       # EXECUTEES : les instructions dont la suite n'a jamais été exécutée
        self.lifted = {}
        for address in self.instructions:
            self.lifted[address] = lift.lift(self.mem, address, self.cs[address], cpu=CPU, table=TABLE)
        self.together = {}
        self.bodies = {entry: self.walk(entry) for entry in sorted(self.entries)}
        # des fonctions qui se sautent l'une dans l'autre en cercle : chaque saut serait un appel C qui ne revient
        # qu'au RET, et la pile du C grandirait à chaque tour ; chacune garde donc le code des autres du cercle
        for component in self.jump_cycles():
            for entry in component:
                self.together[entry] = set(component)
        self.bodies = {entry: self.walk(entry) for entry in sorted(self.entries)}
        self.names = self.choose_names(symbols)
        self.checked = self.checked_boundaries()
        # les points d'attente du profil (WAITS : {instruction: où elle va quand le programme attend}) : là, en mode
        # sans temps, le programme attend sa prochaine interruption (V30_ATTENTE)
        self.waits = dict(getattr(game_profile, "WAITS", {}))
        for address, destination in self.waits.items():
            if address not in self.instructions or destination not in self.successors(address):
                raise SystemExit(f"WAITS : {hex5(address)} -> {hex5(destination)} n'est pas un flot du programme")
        self.waits_written = set()
        # la fonction qui porte chaque destination d'un point d'attente : la plus basse dont le corps la contient
        self.resume_hosts = {}
        for destination in sorted(set(self.waits.values())):
            hosts = [entry for entry in sorted(self.entries) if destination in self.bodies[entry]]
            if hosts:
                self.resume_hosts[destination] = hosts[0]

    def following(self, address):
        cs = self.cs[address]
        ip = (address - (cs << 4)) & 0xFFFF
        return ((cs << 4) + ((ip + self.lifted[address].length) & 0xFFFF)) & 0xFFFFF

    def successors(self, address):
        """Où l'exécution continue dans la même fonction (l'appelé d'un appel est une autre fonction)."""
        instruction = self.instructions[address]
        flow = instruction.flow
        result = []
        if flow in (dis.FLOW_NORMAL, dis.FLOW_BRANCH, dis.FLOW_CALL) and address not in self.falls:
            result.append(self.following(address))
        if flow in (dis.FLOW_BRANCH, dis.FLOW_JUMP) and instruction.target is not None and address not in self.outside:
            result.append(instruction.target)
        return result

    def walk(self, entry):
        body = {}
        stack = [entry]
        together = self.together.get(entry, ())
        while stack:
            address = stack.pop()
            if address in body or (address != entry and address in self.entries and address not in together):
                continue
            body[address] = self.instructions[address]
            stack += self.successors(address)
        return body

    def jump_cycles(self):
        """Les groupes d'entrées qui se sautent l'une dans l'autre en cercle (composantes fortement connexes du graphe
        des sauts entre fonctions, de plus d'une entrée)."""
        edges = {}
        for entry, body in self.bodies.items():
            for address in body:
                for successor in self.successors(address):
                    if successor in self.entries and successor != entry:
                        edges.setdefault(entry, set()).add(successor)
        index, low, on_stack, stack, found = {}, {}, set(), [], []
        counter = 0
        for root in sorted(self.entries):
            if root in index:
                continue
            work = [(root, iter(sorted(edges.get(root, ()))))]
            index[root] = low[root] = counter
            counter += 1
            stack.append(root)
            on_stack.add(root)
            while work:
                node, children = work[-1]
                advanced = False
                for child in children:
                    if child not in index:
                        index[child] = low[child] = counter
                        counter += 1
                        stack.append(child)
                        on_stack.add(child)
                        work.append((child, iter(sorted(edges.get(child, ())))))
                        advanced = True
                        break
                    if child in on_stack:
                        low[node] = min(low[node], index[child])
                if advanced:
                    continue
                work.pop()
                if work:
                    parent = work[-1][0]
                    low[parent] = min(low[parent], low[node])
                if low[node] == index[node]:
                    component = []
                    while True:
                        member = stack.pop()
                        on_stack.discard(member)
                        component.append(member)
                        if member == node:
                            break
                    if len(component) > 1:
                        found.append(sorted(component))
        return found

    def choose_names(self, symbols):
        named = {}
        for symbol in symbols:
            if symbol.kind in ("func", "code"):
                named.setdefault(symbol.address, symbol.name)
        names, used = {}, set()
        for entry in sorted(self.entries):
            name = named.get(entry)
            if name is None or not name.isidentifier():
                name = f"sub_{hex5(entry)}"
            name = f"fn_{name}"
            if name in used:
                name = f"{name}_{hex5(entry)}"
            used.add(name)
            names[entry] = name
        return names

    def checked_boundaries(self):
        """Les instructions après lesquelles la demande d'interruption est regardée même sans budget épuisé : celles
        qui peuvent mettre IE à 1, et celles qui suivent une frontière protégée."""
        checked = set()
        for address, lifter in self.lifted.items():
            for statement in lifter.statements:
                if isinstance(statement, ir.SetFlag) and statement.name == "ie" and \
                        not (isinstance(statement.value, ir.Const) and statement.value.value == 0):
                    checked.add(address)
            if lifter.opcode in PROTECTING and lifter.control.kind == "next":
                checked.add(self.following(address))
        return checked


def empties_queue(lifter):
    if lifter.opcode in EMPTYING:
        return True
    if lifter.opcode == 0xFF:
        modrm = lifter.instruction.modrm
        return modrm is not None and (modrm >> 3) & 7 in EMPTYING_FF
    return False


class FunctionWriter:
    """Écrit une fonction du V30 en une fonction C."""

    def __init__(self, program, entry, strings):
        self.address_en_cours = None
        self.program = program
        self.entry = entry
        self.body = program.bodies[entry]
        self.labels = set()
        self.strings = strings          # les fonctions de chaînes demandées : {(rep, opcode)}

    def transfer(self, target):
        """Le C qui envoie l'exécution en 'target' : un goto dans la fonction, ou un appel terminal."""
        if target != self.entry and target in self.program.entries and target not in self.body:
            return [f"{self.program.names[target]}();", "return;"]
        if target not in self.body:
            raise Unsupported(f"saut vers {hex5(target)}, hors de la fonction {hex5(self.entry)}")
        self.labels.add(target)
        return [f"goto L_{hex5(target)};"]

    def boundary(self, address, ip_text, destination=None):
        """La frontière après l'instruction en 'address', vers 'destination' (l'adresse linéaire où le flot va, s'il
        est connu). Sur un point d'attente du profil (WAITS), V30_ATTENTE l'enveloppe : en mode exact, c'est la même
        frontière ; en mode sans temps (V30_SANS_TEMPS), le programme y attend sa prochaine interruption."""
        lifter = self.program.lifted[address]
        if lifter.opcode in PROTECTING and lifter.control.kind == "next":
            kind = "V30_PROTEGEE"
        elif address in self.program.checked:
            kind = "V30_VERIFIER"
        else:
            kind = "V30_FRONTIERE"
        if destination is not None and self.program.waits.get(address) == destination:
            if kind == "V30_PROTEGEE":
                raise Unsupported(f"{hex5(address)} : point d'attente sur une frontière protégée")
            self.program.waits_written.add(address)
            ip = (destination - (self.program.cs[address] << 4)) & 0xFFFF
            return f"V30_ATTENTE({kind}, {ip_text}); V30_REPRISE(0x{ip:04X}u, 0x{destination:05X}u);"
        return f"{kind}({ip_text});"

    def effect(self, statement, printer):
        name, args = statement.name, statement.args
        values = [printer.expr(arg) for arg in args]
        if name == "port_in":
            if args[1].value == 8:
                return [f"v30.aw = (uint16_t)((v30.aw & 0xFF00u) | V30_ENTREE8({values[0]}));"]
            return [f"v30.aw = V30_ENTREE16({values[0]});"]
        if name == "port_out":
            return [f"V30_SORTIE{args[1].bits}({values[0]}, {values[1]});"]
        if name == "store_if":
            bits = args[2].bits
            return [f"if ({values[0]}) V30_ECRIRE{bits}({values[1]}, (uint{bits}_t)({values[2]}));"]
        if name == "trap":
            return ["V30_PAS_A_PAS();"]
        if name == "halt":
            return ["v30_halte();"]
        if name == "fint":
            return ["v30_fint();"]
        if name in ("add4s", "sub4s", "cmp4s"):
            return [f"v30_{name}({values[0]});"]
        if name == "interrupt" and self.address_en_cours is not None:
            # une interruption logicielle (DIV par zéro, CHKIND, BRKV...) : jamais prise dans les scénarios de Leo ; si elle
            # l'était, une erreur fatale qui donne l'adresse, jamais un remplacement silencieux
            return [f"if ({values[0]}) v30_fatal(\"interruption logicielle, vecteur %02X, en {hex5(self.address_en_cours)} : "
                    f"non modélisée\", (unsigned)({values[1]}));"]
        raise Unsupported(f"effet {name}")

    def instruction_lines(self, address):
        program = self.program
        lifter = program.lifted[address]
        if lifter.invalid:
            raise Unsupported(f"{hex5(address)} : {lifter.invalid}")
        cs = program.cs[address]
        start_ip = (address - (cs << 4)) & 0xFFFF
        next_ip = lifter.next_ip
        length = lifter.length
        control = lifter.control
        printer = emit_c.Printer()
        statements = lifter.statements
        repeat = next((i for i, s in enumerate(statements) if isinstance(s, ir.Effect) and s.name == "repeat"), None)
        lines = []
        if chaines_c.reads_memory(lifter):
            lines.append(f"v30.ip = 0x{next_ip:04X}u;")

        clocks = list(zip(lifter.clock_marks, lifter.clocks))
        if repeat is not None:
            return self.repeat_lines(address, lifter, repeat, clocks, start_ip, next_ip, printer, lines)

        dynamic_total = []
        constant_total = 0
        for clock in lifter.clocks:
            if isinstance(clock, ir.Const):
                constant_total += clock.value
            else:
                dynamic_total.append(printer.expr(clock))
        total = " + ".join(dynamic_total + ([str(constant_total)] if constant_total or not dynamic_total else []))
        at_end = all(mark == len(statements) for mark, _ in clocks)
        for index, statement in enumerate(statements):
            if not at_end:
                for mark, clock in clocks:
                    if mark == index:
                        lines.append(f"V30_CYCLES({printer.expr(clock)});")
            if isinstance(statement, ir.Effect):
                self.address_en_cours = address
                lines += self.effect(statement, printer)
            else:
                lines.append(printer.statement(statement))
        empties = empties_queue(lifter)
        if at_end:
            lines.append(f"V30_FIN{'_VIDE' if empties else ''}({total}, {length});")
        else:
            for mark, clock in clocks:
                if mark == len(statements):
                    lines.append(f"V30_CYCLES({printer.expr(clock)});")
            lines.append(f"V30_FILE{'_VIDE' if empties else ''}({total}, {length});")

        kind = control.kind
        tail = []                  # après le bloc de l'instruction
        following = program.following(address)
        if kind in ("next", "halt"):
            lines.append(self.boundary(address, f"0x{next_ip:04X}u", following))
        elif kind == "goto" and address in program.outside:
            # hors des zones de code (de la RAM) : par le runtime, donc l'interpréteur de secours
            lines.append(self.boundary(address, printer.expr(control.ip)))
            lines.append(f"v30_sauter({printer.expr(control.ip)});")
            lines.append("return;")
        elif kind == "goto":
            lines.append(self.boundary(address, printer.expr(control.ip), control.target))
            lines += self.transfer(control.target)
        elif kind == "branch":
            lines.append(f"if ({printer.expr(control.condition)})")
            lines.append("{")
            if address in program.outside:
                lines.append("\t" + self.boundary(address, printer.expr(control.ip)))
                lines += [f"\tv30_sauter({printer.expr(control.ip)});", "\treturn;"]
            else:
                lines.append("\t" + self.boundary(address, printer.expr(control.ip), control.target))
                lines += ["\t" + line for line in self.transfer(control.target)]
            lines.append("}")
            lines.append(self.boundary(address, f"0x{next_ip:04X}u", following))
        elif kind == "call":
            lines.append(self.boundary(address, printer.expr(control.ip)))
            if control.target is not None and address not in program.outside:
                if control.target not in program.entries:
                    raise Unsupported(f"appel vers {hex5(control.target)}, qui n'est pas une entrée")
                lines.append(f"{program.names[control.target]}();")
            else:
                lines.append(f"v30_appeler({printer.expr(control.ip)});")
            lines.append(f"if (V30_AILLEURS(0x{cs:04X}u, 0x{next_ip:04X}u)) return;")
        elif kind == "jump":
            lines.append(self.boundary(address, printer.expr(control.ip)))
            lines.append(f"v30_sauter({printer.expr(control.ip)});")
            lines.append("return;")
        elif kind == "return":
            # l'IP dépilé est posé avant la frontière : une interruption prise là le pousse
            lines.insert(len(lines) - 1, f"v30.ip = (uint16_t)({printer.expr(control.ip)});")
            lines.append(self.boundary(address, "v30.ip"))
            lines.append("return;")
        else:
            raise Unsupported(f"suite {kind}")
        return lines, tail

    def repeat_lines(self, address, lifter, repeat, clocks, start_ip, next_ip, printer, lines):
        """Une chaîne répétée : les instructions avant l'effet (préfixe), puis la boucle de do_rep* par tranches."""
        statements = lifter.statements
        effect = statements[repeat]
        rep, opcode = effect.args[0].value, effect.args[1].value
        if rep not in REP_NAMES or opcode not in lift.STRING_HANDLERS:
            raise Unsupported(f"{hex5(address)} : répétition {rep:02X} {opcode:02X}")
        if repeat != len(statements) - 1 or lifter.control.kind != "next":
            raise Unsupported(f"{hex5(address)} : une répétition qui n'est pas la dernière instruction de l'IR")
        # le CLK(2) de do_rep* (le dernier avant l'effet) est payé par la fonction de chaîne, à chaque reprise
        rep_clock = max(i for i, (mark, _) in enumerate(clocks) if mark == repeat)
        if not (isinstance(clocks[rep_clock][1], ir.Const) and clocks[rep_clock][1].value == 2):
            raise Unsupported(f"{hex5(address)} : cycles de répétition inattendus")
        self.strings.add((rep, opcode))
        lines.append("v30.cur = 0;")
        for index, statement in enumerate(statements[:repeat]):
            for number, (mark, clock) in enumerate(clocks):
                if mark == index and number != rep_clock:
                    lines.append(f"V30_CYCLES_G({printer.expr(clock)});")
            lines.append(printer.statement(statement))
        for number, (mark, clock) in enumerate(clocks):
            if mark == repeat and number != rep_clock:
                lines.append(f"V30_CYCLES_G({printer.expr(clock)});")
        if any(mark > repeat for mark, _ in clocks):
            raise Unsupported(f"{hex5(address)} : cycles après la répétition")
        self.labels.add(address)
        lines += [
            f"{{",
            f"\tconst uint32_t base_ = {printer.expr(effect.args[2])};",
            f"\tint32_t octets_ = {lifter.length};",
            f"\twhile (v30_rep_{rep:02X}_{opcode:02X}(base_))",
            f"\t{{",
            f"\t\tV30_FILE(v30.cur, octets_);",
            f"\t\toctets_ = 0;",
            f"\t\tswitch (v30_coupure(0x{start_ip:04X}u))",
            f"\t\t{{",
            f"\t\tcase 1: goto L_{hex5(address)};",
            f"\t\tcase 2: return;",
            f"\t\tdefault: break;",
            f"\t\t}}",
            f"\t\tv30.ip = 0x{next_ip:04X}u;",
            f"\t}}",
            f"\tV30_FILE(v30.cur, octets_);",
            f"}}",
            self.boundary(address, f"0x{next_ip:04X}u"),
        ]
        return lines, []

    def write(self):
        # un point de reprise que cette fonction porte (translate.main choisit la fonction de chaque destination)
        resumes = sorted(destination for destination, entry in self.program.resume_hosts.items() if entry == self.entry)
        for destination in resumes:
            self.labels.add(destination)
        order = [self.entry] + sorted(address for address in self.body if address != self.entry)
        chunks = []
        for position, address in enumerate(order):
            instruction = self.body[address]
            lines, tail = self.instruction_lines(address)
            block = [f"/* {hex5(address)}  {instruction.text.rstrip()} */", "{"]
            block += [f"\t{line}" for line in lines]
            block.append("}")
            block += tail
            if instruction.flow in (dis.FLOW_NORMAL, dis.FLOW_BRANCH, dis.FLOW_CALL):
                following = self.program.following(address)
                upcoming = order[position + 1] if position + 1 < len(order) else None
                if address in self.program.falls:
                    cs_ = self.program.cs[address]
                    block += [f"v30_sauter(0x{(following - (cs_ << 4)) & 0xFFFF:04X}u);", "return;"]
                elif following != upcoming or (following in self.program.entries and following not in self.body):
                    block += self.transfer(following)
            chunks.append((address, block))
        text = [f"void {self.program.names[self.entry]}(void)", "{"]
        for destination in resumes:
            text.append(f"\tif (v30_reprise_cible == 0x{destination:05X}u) {{ v30_reprise_cible = 0; "
                        f"goto L_{hex5(destination)}; }}")
        for address, block in chunks:
            if address in self.labels:
                text.append(f"L_{hex5(address)}:")
            text += [f"\t{line}" for line in block]
        text.append("}")
        return "\n".join(text)


def main(arguments):
    output = ROOT / "build" / "generated"
    if "--sortie" in arguments:
        position = arguments.index("--sortie")
        output = Path(arguments[position + 1])
        del arguments[position:position + 2]
    removal = None
    if "--retirer" in arguments:
        position = arguments.index("--retirer")
        removal = arguments[position + 1]
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else ROOT / "rom"
    image = game_profile.rom.build_program(game_profile.rom.load_set(source))
    symbols = analysis.load_symbols(getattr(game_profile, "SYMBOLES", ROOT / "symbols.txt"))
    program = Program(image, symbols)
    removed = set()
    if removal is not None:
        program.resume_hosts = {}       # (les fonctions retirées ne portent pas de reprise : aucune, pour l'essai)
        if removal == "tout":
            removed = set(program.entries)
        else:
            share, _, seed = removal.partition(":")
            chosen = sorted(program.entries)
            removed = set(random.Random(int(seed or 0)).sample(chosen, round(len(chosen) * float(share) / 100)))

    output.mkdir(parents=True, exist_ok=True)
    for old in output.glob("programme_*.c"):
        old.unlink()
    entries = sorted(program.entries)
    strings = set()
    failures = []
    files = []
    for number, first in enumerate(range(0, len(entries), FUNCTIONS_PER_FILE)):
        functions = []
        for entry in entries[first:first + FUNCTIONS_PER_FILE]:
            if entry in removed:
                ip = (entry - (program.cs[entry] << 4)) & 0xFFFF
                functions.append(f"void {program.names[entry]}(void)\n{{\n\t/* retirée (--retirer) */\n"
                                 f"\tv30_interpreter(0x{ip:04X}u);\n}}")
                continue
            try:
                functions.append(FunctionWriter(program, entry, strings).write())
            except Unsupported as problem:
                failures.append((entry, str(problem)))
        name = f"programme_{number:02}.c"
        files.append(name)
        (output / name).write_text(HEADER + '#include "programme.h"\n\n' + "\n\n".join(functions) + "\n",
                                   encoding="utf-8")
    string_functions = [chaines_c.string_function(rep, opcode, cpu=CPU, table=TABLE) for rep, opcode in sorted(strings)]
    (output / "chaines.c").write_text(HEADER + '#include "programme.h"\n\n' + "\n\n".join(string_functions) + "\n",
                                      encoding="utf-8")
    prototypes = [f"void {program.names[entry]}(void);" for entry in entries]
    prototypes += [f"int v30_rep_{rep:02X}_{opcode:02X}(uint32_t base);" for rep, opcode in sorted(strings)]
    resumes = [f"\t{{ 0x{destination:05X}u, 0x{program.cs[destination]:04X}u, {program.names[entry]} }},"
               for destination, entry in sorted(program.resume_hosts.items())]
    guard = f"{game_profile.GUARD}_PROGRAMME_H"
    (output / "programme.h").write_text(
        HEADER + f"#ifndef {guard}\n#define {guard}\n\n#include \"irem/v30.h\"\n\n"
        + "\n".join(prototypes) + "\n\nextern const v30_entree programme_entrees[];\n"
        + "extern const size_t programme_nombre_entrees;\n"
        + "extern const v30_reprise programme_reprises[];\n"
        + "extern const size_t programme_nombre_reprises;\n\n#endif\n", encoding="utf-8")
    table = [f"\t{{ 0x{entry:05X}u, 0x{program.cs[entry]:04X}u, {program.names[entry]} }},"
             for entry in entries if entry not in removed]
    if not table:
        table = ["\t{ 0x00000u, 0x0000u, 0 },     /* (toutes retirées : aucune entrée, la table n'est jamais lue) */"]
    (output / "entrees.c").write_text(
        HEADER + '#include "programme.h"\n\n/* les entrées, par adresse linéaire : v30_appeler et v30_sauter y '
        'cherchent */\nconst v30_entree programme_entrees[] =\n{\n' + "\n".join(table)
        + f"\n}};\n\nconst size_t programme_nombre_entrees = {len(entries) - len(removed)};\n"
        + "\n/* les points de reprise (F2) : la destination d'un point d'attente, et la fonction qui la porte */\n"
        + "const v30_reprise programme_reprises[] =\n{\n"
        + "\n".join(resumes or ["\t{ 0x00000u, 0x0000u, 0 },     /* (aucun : la table n'est jamais lue) */"])
        + f"\n}};\n\nconst size_t programme_nombre_reprises = {len(resumes)};\n", encoding="utf-8")

    missing = sorted(address for address in set(program.waits) - program.waits_written
                     if not any(address in program.bodies[entry] for entry in removed))
    if missing:
        raise SystemExit(f"WAITS : points d'attente non écrits : {[hex5(address) for address in missing]}")
    written = sum(len(body) for body in program.bodies.values())
    print(f"fonctions :        {len(entries)}")
    print(f"instructions :     {written} écrites ({len(program.instructions)} distinctes)")
    print(f"chaînes répétées : {len(strings)} fonctions")
    print(f"points d'attente : {len(program.waits)} ({', '.join(hex5(a) for a in sorted(program.waits))})")
    print(f"fichiers :         {len(files)} + chaines.c, entrees.c, programme.h")
    if removal is not None:
        print(f"retirées :         {len(removed)} fonctions sur {len(entries)} (--retirer {removal})")
    print(f"non traduites :    {len(failures)}")
    for entry, problem in failures[:20]:
        print(f"  {hex5(entry)}  {problem}")
    print(f"Sortie : {output}")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
