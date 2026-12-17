# license:BSD-3-Clause
# copyright-holders:Bryan McPhail, ArcRecomp
"""
Nom :         lift.py
Description : traduit chaque instruction du NEC V30 (mode natif) en IR (v60/ir.py), comme le cœur NEC de
              MAME 0.289 l'exécute : mêmes accès, dans le même ordre et la même largeur, mêmes drapeaux
Version :     0.1.0
Créé :        09-12-2026
Modifié :     09-12-2026
Auteur :      ArcRecomp

Le modèle est le cœur NEC de MAME 0.289 (src/devices/cpu/nec, Bryan McPhail, BSD-3-Clause ; la copie lue est
dans irem/reference/mame/nec/). Chaque gestionnaire de necinstr.hxx est transcrit ici en émission d'IR, dans
l'ordre de ses lectures d'octets (fetch), de ses accès mémoire et de ses cycles. Le lift lit lui-même les octets
de l'instruction, comme MAME : la longueur exécutée (length) est le nombre d'octets que MAME lit, qui diffère de
la longueur du désassembleur dans quelques cas invalides (plus bas). L'Instruction de v30/disassembler.py
(instruction) donne le texte, le mnémonique et le flot, pour l'analyse.

irem/reference/compare_lift_v30_with_mame.py exécute chaque état des familles de l'oracle pas à pas
(oracle_v30_step) sur ce lift, par v30/interpreter.py, et compare registres, IP, PS, PSW et accès.

Registres (indices de l'IR, tous de 16 bits) : AW 0, CW 1, DW 2, BW 3, SP 4, BP 5, IX 6, IY 7 (l'ordre des
registres du ModRM), puis DS1 8, PS 9, SS 10, DS0 11. AL, CL, DL, BL sont les octets bas de AW, CW, DW, BW ; AH,
CH, DH, BH leurs octets hauts. IP n'est pas un registre de l'IR : c'est la suite de l'instruction (control).

Drapeaux (1 bit chacun, à leur place dans PSW) : cy (CY, bit 0), p (P, 2), ac (AC, 4), z (Z, 6), s (S, 7), brk
(BRK, le pas à pas, 8), ie (IE, 9), dir (DIR, 10), ov (V, 11), md (MD, 15). Les bits 1, 12, 13 et 14 de PSW valent
toujours 1, les bits 3 et 5 toujours 0 (CompressFlags). MAME range S, Z et P de façon paresseuse (m_SignVal,
m_ZeroVal, m_ParityVal) : le lift calcule ce que ses macros SF, ZF et PF en tirent. P vaut 1 quand l'octet bas du
résultat a un nombre pair de bits à 1. AC est le bit 4 de (résultat ^ source ^ destination).

Adresses : une adresse linéaire est une valeur de 32 bits, ((segment << 4) + décalage) & 0xFFFFF. Le décalage est
calculé sur 16 bits (m_EO), la base sur 32 ; la somme non masquée (m_EA, jusqu'à 0x10FFEF) est gardée dans un
temporaire, parce que GetnextRMWord en a besoin telle quelle. Les lectures de mémoire sont des Load liés à des
temporaires, dans l'ordre et la largeur des accès de MAME (8 ou 16 bits ; un mot à une adresse impaire reste un
seul accès de 16 bits).

Préfixes, comme MAME les exécute (et non comme le désassembleur les compte) :
- un préfixe de segment (26, 2E, 36, 3E) capture la base de son registre (m_prefix_base) dans un temporaire et
  la donne aux accès dont le segment par défaut est DS0 ou SS ; DS1 (destination des chaînes, INS, ADD4S) et la
  pile (PUSH, POP, CALL...) ne sont jamais remplacés. Le dernier préfixe l'emporte ;
- une répétition (F2, F3, 64, 65) lit l'octet suivant, et encore un après s'il est un préfixe de segment (un
  seul) ; devant une instruction de chaîne, c'est l'effet repeat ; sinon MAME la laisse tomber (« REP...
  invalid ») et exécute l'octet lu comme une nouvelle instruction, préfixe compris ;
- BUSLOCK (F0) est une instruction à elle seule : l'étape s'arrête après lui, même derrière un préfixe.

Effets (le runtime les fait en P5 ; v30/interpreter.py ici). Le nettoyage du noyau garde toujours un Effect :
  port_in PORT BITS                lit le port (8 ou 16 bits) dans AL ou AW
  port_in_memory PORT ADRESSE BITS lit le port et écrit la valeur en mémoire (INM)
  port_out PORT VALEUR             écrit la valeur (8 ou 16 bits) au port
  store_if COND ADRESSE VALEUR     écrit en mémoire seulement si COND (décalages par CL : rien n'est écrit pour 0)
  interrupt COND VECTEUR IP        si COND : l'entrée d'interruption de MAME (nec_interrupt) : PSW poussé, BRK et
                                   IE effacés, MD mis, vecteur lu, PS et IP (l'IP de retour) poussés ; la suite
                                   de l'instruction se fait quand même, comme dans MAME (DIV, CHKIND, BRKV)
  brkem VECTEUR IP                 BRKEM (nec_brk) : MD effacé, PSW, PS et IP poussés, puis le vecteur lu
  trap AVEC_PREFIXE BASE           après POPF et RETI : si BRK est mis, l'instruction suivante est exécutée dans la
                                   même étape (avec le préfixe de segment en cours), puis l'interruption 1
  halt                             HALT
  repeat REP OPCODE BASE           une instruction de chaîne répétée (REP est l'octet du préfixe, BASE la base de
                                   la source, préfixe compris) ; le runtime la fait par string_iteration()
  add4s, sub4s, cmp4s BASE         les opérations décimales sur chaînes (CL chiffres, IX et IY non modifiés)
  ins DÉCALAGE LONGUEUR            INS : le champ de bits en DS1:IY, IY + 2 s'il déborde du mot
  ext DÉCALAGE LONGUEUR BASE       EXT : le champ de bits de BASE:IX dans AW, IX + 2 s'il déborde du mot

Helpers (helper:NOM, purs, définis dans v30/interpreter.py exactement comme MAME) : adj4a, adj4s (+ _cy, _ac),
adjba, adjbs (+ _cy), cvtbd, cvtdb, divu8, div8, divu16, div16 (+ _ok : 1 sans erreur de division), les rotations
comptées rol8, ror8, rolc8, rorc8 et leurs versions 16 (+ _cy), last_ea (m_EA avant l'instruction : 0 dans un V30
neuf). MUL, les décalages, TEST1, SET1, CLR1, NOT1, ROL4, ROR4, PREPARE et DISPOSE s'écrivent en IR ordinaire :
leurs accès sont connus au moment du lift (le niveau de PREPARE est un immédiat, la boucle est déroulée).

Cycles (clocks) : les CLK de MAME, en constantes ou en expressions (parité d'une adresse, nombre de décalages,
branchement pris) ; les effets ajoutent les leurs, et les interruptions les 8 de PUSH PSW. clock_marks dit où
chaque CLK tombe parmi les instructions de l'IR (le nombre d'instructions émises avant lui) : la traduction (P5) les
place au même endroit, parce qu'un accès au bus est daté par les cycles déjà comptés (préfixe, REP). L'interprète y ajoute
la file de préchargement vide au départ (do_prefetch). Ils ne font pas partie de la porte de P3.

Ce que MAME fait autrement que le vrai V30, et que le lift reproduit (MAME est l'oracle de P4 et P5) :
- MUL signé (F6 /5, F7 /5) : CY et V valent 1 dès que AH (ou DW) n'est pas nul, même quand le produit tient dans
  la moitié basse avec son signe ;
- NEG ne touche ni V ni AC ;
- TEST rm,imm (F6 /0, F7 /0) laisse AC, alors que TEST rm,reg et TEST acc,imm l'effacent ;
- BLT (7C) est pris quand S != V et Z = 0 ; BGE (7D) quand Z = 1 ou S = V ;
- CHKIND compare sans signe ;
- les divisions mettent CY = V = 1 quand elles réussissent, 0 sinon (has_div_quirk) ; DIV refuse un quotient de
  -80h (octet) ou -8000h (mot) ;
- ADJBA et ADJBS ajoutent à AH selon AL déjà ajusté ; ADJ4A et ADJ4S testent AL après le premier ajustement ;
- CVTBD et CVTDB ignorent leur octet de base (toujours 10), et CVTBD pose S, Z et P sur AW entier ;
- PUSH SP pousse SP déjà diminué ; FF /6 sur SP pousse l'ancien ;
- GetnextRMWord (LES, LDS, CHKIND, CALL et BR lointains indirects) prend le second mot dans le bloc linéaire de
  64 Ko de m_EA, pas dans le segment ;
- les formes registre de C4, C5, 62, FF /3 et FF /5 lisent le second mot à m_EA + 2, m_EA étant la dernière
  adresse effective calculée (0 dans un V30 neuf, d'où 00002h) : helper:last_ea ;
- PREPARE lit l'affichage à base + BP - 2i sans le ramener dans le segment, et le prend dans un segment remplacé
  par un préfixe ;
- les décalages SHL, SHR, SHRA comptent modulo 32 (le décalage de x86-64 sous le C++ de MAME) ;
- les rotations comptées gardent leur compte entier (8 bits) ; aucune ne change V, sauf par 1 (D0, D1) ;
- les décalages et rotations /6 (SHLA), F6 /1, F7 /1, FE /2-7, FF /7 lisent leur opérande et ne font rien d'autre ;
  8C avec un registre de segment 4-7 ne lit même pas son déplacement ; 8D en forme registre ne fait rien ;
- INS et EXT par registres prennent leurs deux opérandes dans les registres d'octet du ModRM, quel que soit son
  mode, puis écrivent le résultat par PutRMByte : en mémoire si le ModRM en désigne ; INS et EXT par immédiat
  calculent l'adresse effective deux fois, et lisent donc leur déplacement deux fois ;
- D8-DF (FPO1) lisent un octet à l'adresse effective ; 63, 66, 67, F1 sont invalides (10 cycles) ; D6 est SETALC ;
  0F xx inconnu ne coûte rien ; BRKXA et RETXA (0F E0, 0F F0) coûtent 12 cycles et ne font rien ;
- ADD4S, SUB4S et CMP4S prennent la source dans le segment du préfixe, avancent leurs pointeurs sans les ramener à
  16 bits, et posent Z à 1 au départ puis à 0 dès qu'un octet du résultat n'est pas nul ;
- POPF et RETI qui posent BRK exécutent l'instruction suivante dans la même étape, puis l'interruption 1 ;
- BRK nn coûte 50 cycles plus les 8 de PUSH PSW.

Ce qui n'est pas couvert : le mode d'émulation 8080 (après BRKEM, MD = 0) ; les interruptions matérielles ; le
retour d'IP à la fin d'un segment au milieu d'une instruction (le lift lit les octets dans le segment, comme MAME,
mais l'Instruction du désassembleur les lit en linéaire).
"""
from dataclasses import dataclass

from v60 import ir

from . import cycles_v33
from . import disassembler

PROBLEMES_V33 = set()      # (nature, opcode, détail) : un cycle du V30 sans colonne V33 trouvée, ou ambigu (L3)

AW, CW, DW, BW, SP, BP, IX, IY = range(8)
DS1, PS, SS, DS0 = 8, 9, 10, 11
REGISTERS = 12
NAMES = ("aw", "cw", "dw", "bw", "sp", "bp", "ix", "iy", "ds1", "ps", "ss", "ds0")
SEGMENTS = (DS1, PS, SS, DS0)                # par le champ reg du ModRM (8C, 8E) et l'ordre SREGS de MAME
SEGMENT_PREFIXES = {0x26: DS1, 0x2E: PS, 0x36: SS, 0x3E: DS0}
REPEATS = {0xF2: "repne", 0xF3: "rep", 0x64: "repnc", 0x65: "repc"}
STRINGS = frozenset((0x6C, 0x6D, 0x6E, 0x6F, 0xA4, 0xA5, 0xA6, 0xA7, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF))
COMPARES = frozenset((0xA6, 0xA7, 0xAE, 0xAF))  # les chaînes qui comparent (REP les arrête sur Z)
FLAGS = ("cy", "p", "ac", "z", "s", "brk", "ie", "dir", "ov", "md")
FLAG_BITS = {"cy": 0, "p": 2, "ac": 4, "z": 6, "s": 7, "brk": 8, "ie": 9, "dir": 10, "ov": 11, "md": 15}
PSW_ONES = 0x7002                            # bits toujours à 1 dans PSW (CompressFlags)
# V35 (L3 du V35) : IBRK (bit 1), F0 (bit 3) et F1 (bit 5) sont de vrais drapeaux, MD (bit 15) l'est aussi ; les bits
# 12 à 14 (RB, la banque de registres) valent 7 (SetRB(7) au RESET ; seuls BRKCS, RETRBI et TSKSW la changent)
FLAGS_V35 = FLAGS + ("ibrk", "f0", "f1")
FLAG_BITS_V35 = dict(FLAG_BITS, ibrk=1, f0=3, f1=5)
PSW_ONES_V35 = 0x7000

# Vecteurs d'interruption (necpriv.ipp)
VECTOR_DIVIDE = 0
VECTOR_TRAP = 1
VECTOR_BRKV = 4
VECTOR_CHKIND = 5

# Adresse effective : (premier registre, second registre ou None, segment par défaut), par le champ rm (necea.h)
EA_FORMS = {0: (BW, IX, DS0), 1: (BW, IY, DS0), 2: (BP, IX, SS), 3: (BP, IY, SS), 4: (IX, None, DS0),
            5: (IY, None, DS0), 6: (BP, None, SS), 7: (BW, None, DS0)}

ALU = ("add", "or", "addc", "subc", "and", "sub", "xor", "cmp")    # par (opcode >> 3) & 7 et par le groupe 80-83


class Symbolique:
    """Une valeur connue à l'exécution seulement : le mode « gabarit » de l'interpréteur de secours (v30/interprete.py)
    les donne au lift à la place des octets de déplacement et d'immédiat, et parfois des champs du ModRM. Le lift
    ordinaire (traduction, P3) n'en voit jamais : chaque branche qui les traite est sans effet sur lui."""


@dataclass
class Control:
    """Comment l'exécution continue après l'instruction.
    next     à l'instruction suivante (next_ip)
    goto     à 'ip' (constante), 'target' étant l'adresse linéaire (sauts fixes, proches ou lointains : PS est
             posé par les instructions)
    branch   à 'ip' si 'condition' (1 bit), sinon à la suivante
    call     à 'ip', l'adresse de retour poussée par les instructions ; 'target' si elle est fixe
    jump     à 'ip' calculé (saut indirect)
    return   à 'ip' dépilé (RET, RETF, RETI)
    halt     HALT
    'ip' est une valeur de l'IR de 16 bits (constante ou temporaire). Une interruption prise pendant
    l'instruction (effets interrupt et brkem) remplace cette suite par l'adresse de son gestionnaire."""
    kind: str = "next"
    ip: object = None
    target: int = None
    condition: object = None


# ---- valeurs de l'IR ----

def c1(value):
    if isinstance(value, Symbolique):
        return value.noeud(1)
    return ir.const(value, 1)


def c8(value):
    if isinstance(value, Symbolique):
        return value.noeud(8)
    return ir.const(value, 8)


def c16(value):
    if isinstance(value, Symbolique):
        return value.noeud(16)
    return ir.const(value, 16)


def c32(value):
    if isinstance(value, Symbolique):
        return value.noeud(32)
    return ir.const(value, 32)


def reg16(index):
    if isinstance(index, Symbolique):
        return index.registre16()
    return ir.Reg(index, 16)


def flag(name):
    return ir.Flag(name)


def op(name, a, b):
    return ir.op(name, (a, b), a.bits)


def lnot(value):
    return ir.op("eq", (value, ir.const(0, value.bits)), 1)


def land(a, b):
    return ir.op("and", (a, b), 1)


def lor(a, b):
    return ir.op("or", (a, b), 1)


def lxor(a, b):
    return ir.op("xor", (a, b), 1)


def select(condition, if_true, if_false):
    return ir.op("select", (condition, if_true, if_false), if_true.bits)


def parity(value):
    """P : 1 quand l'octet bas a un nombre pair de bits à 1 (parity_table[(BYTE)x])."""
    return ir.op("parity", (ir.trunc(value, 8),), 1)


def segment_base(index):
    """Sreg << 4, sur 32 bits."""
    return ir.op("shl", (ir.zext(reg16(index), 32), c8(4)), 32)


def linear(base, offset):
    """(base + décalage de 16 bits) & 0xFFFFF : une adresse du bus."""
    return op("and", op("add", base, ir.zext(offset, 32)), c32(0xFFFFF))


def bus(address):
    """Une somme non masquée (m_EA) ramenée sur les 20 bits du bus."""
    return op("and", address, c32(0xFFFFF))


def signed8(value):
    if isinstance(value, Symbolique):
        return value.signe8()
    value &= 0xFF
    return value - 0x100 if value & 0x80 else value


def condition_of(opcode):
    """La condition de Bcc (70-7F), comme les macros de MAME la testent (BLT et BGE comprises)."""
    z, s, ov, cy, p = flag("z"), flag("s"), flag("ov"), flag("cy"), flag("p")
    table = {
        0x70: ov, 0x71: lnot(ov), 0x72: cy, 0x73: lnot(cy), 0x74: z, 0x75: lnot(z),
        0x76: lor(cy, z), 0x77: lnot(lor(cy, z)), 0x78: s, 0x79: lnot(s), 0x7A: p, 0x7B: lnot(p),
        0x7C: land(lxor(s, ov), lnot(z)),               # MAME : (SF != OF) && !ZF
        0x7D: lor(z, lnot(lxor(s, ov))),                # MAME : ZF || (SF == OF)
        0x7E: lor(z, lxor(s, ov)),
        0x7F: land(lnot(lxor(s, ov)), lnot(z)),
    }
    return table[opcode]


def psw_value(cpu="V30"):
    """PSW comme CompressFlags le compose, sur 16 bits."""
    if cpu == "V35":
        value = c16(PSW_ONES_V35)
        for name in FLAGS_V35:
            value = op("or", value, op("shl", ir.zext(flag(name), 16), c8(FLAG_BITS_V35[name])))
        return value
    value = c16(PSW_ONES)
    for name in FLAGS:
        value = op("or", value, op("shl", ir.zext(flag(name), 16), c8(FLAG_BITS[name])))
    return value


# ---- le lift d'une instruction ----

class Lifter:
    """L'IR d'une instruction : ses instructions (statements), sa suite (control), ses cycles (clocks), et ce que
    MAME en lit (length octets, à partir de address, dans le segment cs)."""

    def __init__(self, mem, address, cs, prefix="t", inherited_base=None, cpu="V30", table=None):
        self.mem = mem
        self.table = table          # V35 en mode sécurisé (MF = 0) : la table de déchiffrement des opcodes ; None sinon
        self.cpu = cpu              # « V30 » (par défaut) ou « V33 » (L3) : les colonnes de cycles et quelques écarts
        self.cs = cs & 0xFFFF
        self.address = address & 0xFFFFF
        self.ip = (address - (self.cs << 4)) & 0xFFFF          # m_ip, le curseur des octets lus
        self.start_ip = self.ip
        self.length = 0
        self.prefix = prefix
        self.count = 0
        self.statements = []
        self.control = Control()
        self.clocks = []
        self.clock_marks = []       # pour chaque CLK, le nombre d'instructions de l'IR émises avant lui (P5)
        # m_prefix_base quand m_seg_prefix est vrai : la base du segment du préfixe en cours (un temporaire, ou une
        # constante quand l'instruction est exécutée par le pas à pas derrière une instruction préfixée)
        self.prefix_base = None if inherited_base is None else c32(inherited_base)
        self.ea = None              # m_EA (non masquée), une fois calculée dans l'instruction
        self.eo = None              # m_EO, le décalage de 16 bits
        self.non_modelise = None    # V35 : ce que le lift ne modélise pas (banques de registres, STOP) : un message
        self.invalid = None         # le message de MAME (logerror) pour un opcode invalide ou indéfini
        self.prefixes = []          # les préfixes exécutés, par leur nom
        self.repeat = None          # le préfixe de répétition appliqué à une chaîne
        self.opcode = None          # l'opcode exécuté (0x0Fxx pour les opcodes à deux octets)
        self.instruction = None

    # ---- octets de l'instruction ----

    def fetch(self):
        """fetch() de MAME : l'octet en (PS << 4) + IP, IP avançant sur 16 bits."""
        value = self.mem.r8(((self.cs << 4) + self.ip) & 0xFFFFF)
        self.ip = (self.ip + 1) & 0xFFFF
        self.length += 1
        return value

    def fetchop(self):
        """fetchop() de MAME : comme fetch(), mais l'octet d'opcode passe par la table de déchiffrement du V35 (MF = 0)."""
        value = self.fetch()
        return self.table[value] if self.table else value

    def fetchword(self):
        low = self.fetch()
        return low | self.fetch() << 8

    @property
    def next_ip(self):
        return self.ip

    @property
    def next_address(self):
        return ((self.cs << 4) + self.ip) & 0xFFFFF

    # ---- instructions de l'IR ----

    def emit(self, statement):
        self.statements.append(statement)

    def temp(self, value, hint="value"):
        self.count += 1
        temp = ir.Temp(f"{self.prefix}{self.count}_{hint}", value.bits)
        self.emit(ir.SetTemp(temp, value))
        return temp

    def held(self, value, hint="value"):
        """'value' lisible plusieurs fois : une constante, un temporaire, ou un nouveau temporaire."""
        return value if isinstance(value, (ir.Const, ir.Temp)) else self.temp(value, hint)

    def load(self, address, bits, hint="value"):
        return self.temp(ir.Load(address, bits), hint)

    def store(self, address, value, bits=None):
        bits = bits or value.bits
        self.emit(ir.Store(address, value, bits))

    def effect(self, name, *args):
        self.emit(ir.Effect(name, tuple(args)))

    def set_flag(self, name, value):
        self.emit(ir.SetFlag(name, value))

    # ---- les colonnes de cycles du V33 (L3) : MAME écrit CLKS(v20, v30, v33), CLKM, CLKR, CLKW ; les nombres du lift
    # sont ceux du V30, et v30/cycles_v33.py (relevé de MAME par irem/reference/colonnes_v33.py) en donne la colonne du
    # V33, retrouvée par l'opcode et par les valeurs du V30 ----

    def _macros(self):
        return cycles_v33.MACROS.get(self.opcode, ())

    def _trouver(self, genre, test, resultat):
        """Le résultat de la macro `genre` de l'opcode courant dont les nombres du V30 passent `test` ; None si
        aucune ; plusieurs résultats différents sont un problème (relevé dans PROBLEMES_V33)."""
        trouves = {resultat(args) for nom, args in self._macros() if nom == genre and test(args)}
        if len(trouves) > 1:
            PROBLEMES_V33.add(("ambigu", self.opcode, genre))
        return next(iter(trouves)) if trouves else None

    def v33_clk(self, valeur):
        """Un CLK(n) ou un CLKS(v20, valeur, v33) du lift : la colonne du V33."""
        trouves = {args[0] for nom, args in self._macros() if nom == "CLK" and args[0] == valeur}
        trouves |= {args[2] for nom, args in self._macros() if nom == "CLKS" and args[1] == valeur}
        if not trouves:
            PROBLEMES_V33.add(("absent", self.opcode, valeur))
            return valeur
        if len(trouves) > 1:
            PROBLEMES_V33.add(("ambigu", self.opcode, valeur))
        return min(trouves) if self.opcode is None else sorted(trouves)[0]

    def v33_expression(self, valeur):
        """Les constantes d'une expression de cycles (select entre deux nombres) passent à la colonne du V33."""
        if isinstance(valeur, ir.Const):
            return c32(self.v33_clk(valeur.value))
        if isinstance(valeur, ir.Op) and valeur.name == "select":
            condition, vrai, faux = valeur.args
            if isinstance(vrai, ir.Const) and isinstance(faux, ir.Const):     # (impair, pair) d'un CLKW ou d'un CLKR
                paire = (vrai.value, faux.value)
                trouve = self._trouver("CLKW", lambda a: (a[1], a[4]) == paire, lambda a: (a[2], a[5]))
                if trouve is None:
                    trouve = self._trouver("CLKR", lambda a: (a[1], a[4]) == paire, lambda a: (a[2], a[5]))
                if trouve is not None:
                    return select(condition, c32(trouve[0]), c32(trouve[1]))
            return select(condition, self.v33_expression(vrai), self.v33_expression(faux))
        return valeur

    def clk_selon(self, offset, odd, even):
        """CLKW d'un décalage lu dans l'instruction (entier, ou valeur symbolique) : impair ou pair."""
        if self.cpu == "V33":
            trouve = self._trouver("CLKW", lambda a: (a[1], a[4]) == (odd, even), lambda a: (a[2], a[5]))
            if trouve is None:
                PROBLEMES_V33.add(("CLKW absent", self.opcode, (odd, even)))
            else:
                odd, even = trouve
        self._brut(odd_even(offset, odd, even))

    def clk_pour(self, opcode, value):
        """CLK d'une macro qui vit dans le gestionnaire d'un autre opcode (le POPF de RETI) : sa colonne V33."""
        propre, self.opcode = self.opcode, opcode
        try:
            self.clk(value)
        finally:
            self.opcode = propre

    def clk(self, value):
        """CLK : un nombre de cycles, ou une expression (liée à un temporaire si elle lit l'état)."""
        if self.cpu == "V33" and not self._sans_colonne:
            if isinstance(value, int):
                value = self.v33_clk(value)
            else:
                value = self.v33_expression(value)
        if isinstance(value, int):
            value = c32(value)
        elif not isinstance(value, (ir.Const, ir.Temp)):
            value = self.temp(value, "cycles")
        self.clocks.append(value)
        self.clock_marks.append(len(self.statements))

    def v(self, v30, v33):
        """Une colonne de cycles de MAME (CLKS, CLKM...) : la valeur du V30, ou celle du V33 (L3)."""
        return v33 if self.cpu == "V33" else v30

    def clk_parity(self, address, odd, even):
        """CLKW : selon la parité d'une adresse ou d'un registre."""
        if self.cpu == "V33":
            trouve = self._trouver("CLKW", lambda a: (a[1], a[4]) == (odd, even), lambda a: (a[2], a[5]))
            if trouve is None:      # CLKR (impair, pair) sans « registre » : la forme mémoire d'un CLKR
                trouve = self._trouver("CLKR", lambda a: (a[1], a[4]) == (odd, even), lambda a: (a[2], a[5]))
            if trouve is None:
                PROBLEMES_V33.add(("parité absente", self.opcode, (odd, even)))
            else:
                odd, even = trouve
        self._brut(select(ir.bit(address, 0), c32(odd), c32(even)))

    def clkr(self, modrm, register, odd, even):
        """CLKR : 'register' en forme registre, sinon selon la parité de m_EA."""
        if self.cpu == "V33":
            trouve = self._trouver("CLKR", lambda a: (a[1], a[4], a[6]) == (odd, even, register),
                                   lambda a: (a[2], a[5]))
            if trouve is None:
                PROBLEMES_V33.add(("CLKR absent", self.opcode, (register, odd, even)))
            else:
                odd, even = trouve
        if modrm >= 0xC0:
            self._brut(register)
        else:
            self.clk_parity_brut(self.ea, odd, even)

    def clkm(self, modrm, register, memory):
        if self.cpu == "V33":
            trouve = self._trouver("CLKM", lambda a: (a[1], a[4]) == (register, memory), lambda a: (a[2], a[5]))
            if trouve is None:
                PROBLEMES_V33.add(("CLKM absent", self.opcode, (register, memory)))
            else:
                register, memory = trouve
        self._brut(register if modrm >= 0xC0 else memory)

    _sans_colonne = False

    def _brut(self, valeur):
        """CLK d'une valeur déjà dans la colonne du processeur."""
        self._sans_colonne = True
        try:
            self.clk(valeur)
        finally:
            self._sans_colonne = False

    def clk_parity_brut(self, address, odd, even):
        self._brut(select(ir.bit(address, 0), c32(odd), c32(even)))

    # ---- registres ----

    def read8(self, number):
        """Un registre d'octet par son numéro du ModRM : AL CL DL BL AH CH DH BH."""
        word = reg16(number & 3)
        if number < 4:
            return ir.trunc(word, 8)
        return ir.trunc(op("shr", word, c8(8)), 8)

    def write8(self, number, value):
        index = number & 3
        wide = ir.zext(value, 16)
        if number < 4:
            new = op("or", op("and", reg16(index), c16(0xFF00)), wide)
        else:
            new = op("or", op("and", reg16(index), c16(0x00FF)), op("shl", wide, c8(8)))
        self.emit(ir.SetReg(index, new))

    def write16(self, index, value):
        self.emit(ir.SetReg(index, value))

    def add16(self, index, amount):
        self.emit(ir.SetReg(index, op("add", reg16(index), c16(amount & 0xFFFF))))

    # ---- segments et adresses ----

    def default_base(self, segment):
        """DefaultBase : la base du préfixe pour DS0 et SS quand un préfixe est en cours, sinon Sreg << 4."""
        if self.prefix_base is not None and segment in (DS0, SS):
            return self.prefix_base
        return segment_base(segment)

    def compute_ea(self, modrm):
        """s_GetEA[modrm] : lit le déplacement, calcule m_EO (16 bits) et m_EA (base + m_EO, non masquée)."""
        mod, rm = modrm >> 6, modrm & 7
        if mod == 0 and rm == 6:
            offset = c16(self.fetchword())
            segment = DS0
        else:
            first, second, segment = EA_FORMS[rm]
            offset = reg16(first)
            if second is not None:
                offset = op("add", offset, reg16(second))
            if mod == 1:
                offset = op("add", offset, c16(signed8(self.fetch()) & 0xFFFF))
            elif mod == 2:
                offset = op("add", offset, c16(self.fetchword()))
        self.eo = offset
        self.ea = self.temp(op("add", self.default_base(segment), ir.zext(offset, 32)), "ea")
        return self.ea

    def hidden_ea(self):
        """m_EA quand l'instruction n'en a pas calculé : celle de la dernière instruction qui l'a fait."""
        return ir.op("helper:last_ea", (), 32)

    def get_rm8(self, modrm, hint="value"):
        if modrm >= 0xC0:
            return self.read8(modrm & 7)
        return self.load(bus(self.compute_ea(modrm)), 8, hint)

    def get_rm16(self, modrm, hint="value"):
        if modrm >= 0xC0:
            return reg16(modrm & 7)
        return self.load(bus(self.compute_ea(modrm)), 16, hint)

    def putback_rm8(self, modrm, value):
        """PutbackRMByte : au registre, ou à m_EA déjà calculée."""
        if modrm >= 0xC0:
            self.write8(modrm & 7, value)
        else:
            self.store(bus(self.ea), value, 8)

    def putback_rm16(self, modrm, value):
        if modrm >= 0xC0:
            self.write16(modrm & 7, value)
        else:
            self.store(bus(self.ea), value, 16)

    def put_rm8(self, modrm, value):
        """PutRMByte : calcule l'adresse effective maintenant (et lit son déplacement) avant d'écrire."""
        if modrm >= 0xC0:
            self.write8(modrm & 7, value)
        else:
            self.store(bus(self.compute_ea(modrm)), value, 8)

    def put_rm16(self, modrm, value):
        if modrm >= 0xC0:
            self.write16(modrm & 7, value)
        else:
            self.store(bus(self.compute_ea(modrm)), value, 16)

    def next_rm_word(self):
        """GetnextRMWord : le mot en (m_EA & 0xF0000) | ((m_EA + 2) & 0xFFFF), dans le bloc de 64 Ko."""
        ea = self.ea if self.ea is not None else self.hidden_ea()
        address = op("or", op("and", ea, c32(0xF0000)), op("and", op("add", ea, c32(2)), c32(0xFFFF)))
        return self.load(address, 16, "next")

    def memory(self, segment, offset):
        """L'adresse de GetMemB / PutMemB : DefaultBase(segment) + décalage de 16 bits, sur le bus."""
        return linear(self.default_base(segment), offset)

    # ---- pile (PUSH et POP de MAME : toujours SS, jamais de préfixe) ----

    def stack(self):
        return linear(segment_base(SS), reg16(SP))

    def push(self, value):
        """SP -= 2, puis l'écriture : une valeur qui lit SP lit le SP déjà diminué (PUSH SP)."""
        self.add16(SP, -2)
        self.store(self.stack(), value, 16)

    def pop(self, hint="value"):
        value = self.load(self.stack(), 16, hint)
        self.add16(SP, 2)
        return value

    # ---- drapeaux ----

    def szp(self, result):
        """SetSZPF_Byte et SetSZPF_Word : S, Z sur la largeur du résultat, P sur son octet bas."""
        self.set_flag("s", ir.bit(result, result.bits - 1))
        self.set_flag("z", lnot(result))
        self.set_flag("p", parity(result))

    def alu(self, name, destination, source):
        """ADDB/ADDW, ADDC, SUB, SUBC, AND, OR, XOR et CMP (SUB sans écriture) : le résultat (un temporaire)."""
        bits = destination.bits
        destination = self.held(destination, "left")
        source = self.held(source, "right")
        if name in ("and", "or", "xor"):
            result = self.temp(ir.op(name, (destination, source), bits), name)
            self.set_flag("cy", c1(0))
            self.set_flag("ov", c1(0))
            self.set_flag("ac", c1(0))
            self.szp(result)
            return result
        if name in ("addc", "subc"):
            carry = self.held(flag("cy"), "carry")
        else:
            carry = c1(0)
        if name in ("add", "addc"):
            whole = op("add", destination, source)
            if name == "addc":
                whole = op("add", whole, ir.zext(carry, bits))
            result = self.temp(whole, "sum")
            self.set_flag("cy", ir.op("carry_add", (destination, source, carry), 1))
            self.set_flag("ov", ir.op("overflow_add", (destination, source, carry), 1))
        else:
            whole = op("sub", destination, source)
            if name == "subc":
                whole = op("sub", whole, ir.zext(carry, bits))
            result = self.temp(whole, "difference")
            self.set_flag("cy", ir.op("carry_sub", (destination, source, carry), 1))
            self.set_flag("ov", ir.op("overflow_sub", (destination, source, carry), 1))
        self.set_flag("ac", ir.bit(op("xor", op("xor", destination, source), result), 4))
        self.szp(result)
        return result

    def step_increment(self, bits):
        """-2 * m_DF + 1 (octets) ou -4 * m_DF + 2 (mots), sur 16 bits."""
        size = bits // 8
        return select(flag("dir"), c16(-size & 0xFFFF), c16(size))

    def advance(self, index, bits):
        self.emit(ir.SetReg(index, op("add", reg16(index), self.step_increment(bits))))

    # ---- l'exécution ----

    def dispatch(self, opcode):
        """s_nec_instruction[opcode] : l'opcode exécuté est le dernier octet qui n'est pas un préfixe."""
        if opcode not in SEGMENT_PREFIXES and opcode not in REPEATS:
            self.opcode = opcode
        (HANDLERS_V35 if self.cpu == "V35" else HANDLERS)[opcode](self, opcode)


def lift(mem, address, cs, prefix="t", inherited_base=None, decode=True, cpu="V30", table=None):
    """Le Lifter de l'instruction à l'adresse linéaire 'address', exécutée avec PS = 'cs'. 'inherited_base' : la
    base d'un préfixe de segment encore en cours (le pas à pas après une instruction préfixée). cpu : « V30 » ou
    « V33 » (L3)."""
    lifter = Lifter(mem, address, cs, prefix, inherited_base, cpu, table)
    lifter.dispatch(lifter.fetchop())
    if decode:
        lifter.instruction = disassembler.decode(mem, lifter.address, lifter.cs, cpu, table)
    return lifter


def string_iteration(opcode, source_base, prefix="s", cpu="V30"):
    """Un tour d'une chaîne répétée (l'effet repeat) : les instructions de l'opcode seul, sa source prise à la base
    'source_base' (une valeur de 32 bits : celle du préfixe ou de DS0), et ses cycles."""
    lifter = Lifter(disassembler.FlatMemory(b""), 0, 0, prefix, None, cpu)
    lifter.prefix_base = c32(source_base)
    lifter.opcode = opcode
    STRING_HANDLERS[opcode](lifter)
    return lifter


# ---- les gestionnaires (necinstr.hxx), rangés par familles ----
# Chacun reçoit le lifter et l'octet d'opcode qui l'a choisi.

def do_alu(lifter, opcode):
    """00-3D : les huit opérations sur br8, wr16, r8b, r16w, ald8, axd16."""
    name = ALU[(opcode >> 3) & 7]
    form = opcode & 7
    cmp = name == "cmp"
    operation = "sub" if cmp else name
    if form in (0, 1):
        modrm = lifter.fetch()
        if form == 0:
            source = lifter.read8((modrm >> 3) & 7)
            destination = lifter.get_rm8(modrm, "rm")
        else:
            source = reg16((modrm >> 3) & 7)
            destination = lifter.get_rm16(modrm, "rm")
        result = lifter.alu(operation, destination, source)
        if not cmp:
            (lifter.putback_rm8 if form == 0 else lifter.putback_rm16)(modrm, result)
        if form == 0:
            lifter.clkm(modrm, 2, 11 if cmp else 16)
        else:
            lifter.clkr(modrm, 2, *((15, 11) if cmp else (24, 16)))
    elif form in (2, 3):
        modrm = lifter.fetch()
        if form == 2:
            destination = lifter.read8((modrm >> 3) & 7)
            source = lifter.get_rm8(modrm, "rm")
        else:
            destination = reg16((modrm >> 3) & 7)
            source = lifter.get_rm16(modrm, "rm")
        result = lifter.alu(operation, destination, source)
        if not cmp:
            if form == 2:
                lifter.write8((modrm >> 3) & 7, result)
            else:
                lifter.write16((modrm >> 3) & 7, result)
        if form == 2:
            lifter.clkm(modrm, 2, 11)
        else:
            lifter.clkr(modrm, 2, 15, 11)
    elif form == 4:
        source = c8(lifter.fetch())
        result = lifter.alu(operation, lifter.read8(0), source)
        if not cmp:
            lifter.write8(0, result)
        lifter.clk(4)
    else:
        source = c16(lifter.fetchword())
        result = lifter.alu(operation, reg16(AW), source)
        if not cmp:
            lifter.write16(AW, result)
        lifter.clk(4)


def do_push_segment(lifter, opcode):
    lifter.push(reg16({0x06: DS1, 0x0E: PS, 0x16: SS, 0x1E: DS0}[opcode]))
    lifter.clk(8)


def do_pop_segment(lifter, opcode):
    value = lifter.pop("segment")
    lifter.write16({0x07: DS1, 0x17: SS, 0x1F: DS0}[opcode], value)
    lifter.clk(8)


def do_segment_prefix(lifter, opcode):
    """26, 2E, 36, 3E : m_seg_prefix et m_prefix_base, 2 cycles, puis l'opcode suivant ; le préfixe s'éteint après."""
    segment = SEGMENT_PREFIXES[opcode]
    lifter.prefixes.append(NAMES[segment])
    lifter.prefix_base = lifter.temp(segment_base(segment), "prefix")
    lifter.clk(2)
    lifter.dispatch(lifter.fetchop())
    lifter.prefix_base = None


def do_repeat(lifter, opcode):
    """F2, F3, 64, 65 : start_rep, puis do_rep* : la chaîne répétée, ou l'octet lu exécuté sans répétition."""
    lifter.prefixes.append(REPEATS[opcode])
    following = lifter.fetchop()
    if following in SEGMENT_PREFIXES:
        segment = SEGMENT_PREFIXES[following]
        lifter.prefixes.append(NAMES[segment])
        lifter.prefix_base = lifter.temp(segment_base(segment), "prefix")
        following = lifter.fetchop()
        lifter.clk(2)
    if following in STRINGS:
        lifter.repeat = REPEATS[opcode]
        lifter.opcode = following
        lifter.clk(2)
        lifter.effect("repeat", c8(opcode), c8(following), lifter.default_base(DS0))
    else:
        lifter.invalid = f"{REPEATS[opcode].upper()} invalid"
        lifter.dispatch(following)
    lifter.prefix_base = None


def do_buslock(lifter, opcode):
    """F0 : une instruction à part entière (m_no_interrupt), 2 cycles."""
    lifter.prefixes.append("buslock")
    lifter.clk(2)


def do_adjust4(lifter, opcode):
    """27 ADJ4A (DAA) et 2F ADJ4S (DAS) : helpers adj4a et adj4s."""
    name = "adj4a" if opcode == 0x27 else "adj4s"
    al = lifter.held(lifter.read8(0), "al")
    ac = lifter.held(flag("ac"), "ac")
    cy = lifter.held(flag("cy"), "cy")
    args = (al, ac, cy)
    result = lifter.temp(ir.op(f"helper:{name}", args, 8), name)
    lifter.set_flag("cy", ir.op(f"helper:{name}_cy", args, 1))
    lifter.set_flag("ac", ir.op(f"helper:{name}_ac", args, 1))
    lifter.write8(0, result)
    lifter.szp(result)
    lifter.clk(3)


def do_adjustb(lifter, opcode):
    """37 ADJBA (AAA) et 3F ADJBS (AAS) : AW et CY = AC selon helpers adjba et adjbs."""
    name = "adjba" if opcode == 0x37 else "adjbs"
    aw = lifter.held(reg16(AW), "aw")
    ac = lifter.held(flag("ac"), "ac")
    args = (aw, ac)
    result = lifter.temp(ir.op(f"helper:{name}", args, 16), name)
    adjusted = lifter.temp(ir.op(f"helper:{name}_cy", args, 1), "adjusted")
    lifter.set_flag("ac", adjusted)
    lifter.set_flag("cy", adjusted)
    lifter.write16(AW, result)
    lifter.clk(7)


def do_inc_dec_word(lifter, opcode):
    """40-4F : INC et DEC d'un registre de 16 bits ; CY ne change pas."""
    index = opcode & 7
    value = lifter.held(reg16(index), "value")
    increment = opcode < 0x48
    result = lifter.temp(op("add" if increment else "sub", value, c16(1)), "inc" if increment else "dec")
    lifter.set_flag("ov", ir.op("eq", (value, c16(0x7FFF if increment else 0x8000)), 1))
    lifter.set_flag("ac", ir.bit(op("xor", op("xor", result, value), c16(1)), 4))
    lifter.szp(result)
    lifter.write16(index, result)
    lifter.clk(2)


def do_push_register(lifter, opcode):
    lifter.push(reg16(opcode & 7))
    lifter.clk(8)


def do_pop_register(lifter, opcode):
    value = lifter.pop("value")
    lifter.write16(opcode & 7, value)
    lifter.clk(8)


def do_pusha(lifter, opcode):
    """60 PUSH R : l'ancien SP est poussé à sa place."""
    old_sp = lifter.temp(reg16(SP), "sp")
    for index in (AW, CW, DW, BW):
        lifter.push(reg16(index))
    lifter.push(old_sp)
    for index in (BP, IX, IY):
        lifter.push(reg16(index))
    lifter.clk(35)


def do_popa(lifter, opcode):
    """61 POP R : le mot de SP est lu et jeté."""
    for index in (IY, IX, BP, None, BW, DW, CW, AW):
        value = lifter.pop("value" if index is not None else "skipped")
        if index is not None:
            lifter.write16(index, value)
    lifter.clk(43)


def do_chkind(lifter, opcode):
    """62 CHKIND (BOUND) : bornes en rm et au mot suivant (GetnextRMWord), comparaison sans signe."""
    modrm = lifter.fetch()
    low = lifter.held(lifter.get_rm16(modrm, "low"), "low")
    high = lifter.next_rm_word()
    value = lifter.held(reg16((modrm >> 3) & 7), "index")
    outside = lor(ir.op("ult", (value, low), 1), ir.op("ult", (high, value), 1))
    lifter.effect("interrupt", outside, c8(VECTOR_CHKIND), c16(lifter.next_ip))
    lifter.clk(20)


def do_invalid(lifter, opcode):
    """63, 66, 67, F1 : i_invalid, 10 cycles."""
    lifter.invalid = "Invalid Opcode"
    lifter.clk(10)


def do_push_immediate(lifter, opcode):
    """68 PUSH imm16, 6A PUSH imm8 étendu."""
    if opcode == 0x68:
        value = lifter.fetchword()
    else:
        value = signed8(lifter.fetch()) & 0xFFFF
    lifter.push(c16(value))
    if opcode == 0x68:
        lifter.clk_parity(reg16(SP), 12, 8)
    else:
        lifter.clk_parity(reg16(SP), 11, 7)


def do_multiply_immediate(lifter, opcode):
    """69 et 6B : MUL reg, rm, imm (signé) ; CY = V = le produit ne tient pas sur 16 bits signés."""
    modrm = lifter.fetch()
    source = lifter.held(lifter.get_rm16(modrm, "rm"), "multiplicand")
    if opcode == 0x69:
        immediate = lifter.fetchword()
    else:
        immediate = signed8(lifter.fetch()) & 0xFFFF
    product = lifter.temp(op("mul", ir.sext(source, 32), ir.sext(c16(immediate), 32)), "product")
    overflow = ir.op("ne", (product, ir.sext(ir.trunc(product, 16), 32)), 1)
    lifter.set_flag("cy", overflow)
    lifter.set_flag("ov", overflow)
    lifter.write16((modrm >> 3) & 7, ir.trunc(product, 16))
    if opcode == 0x69:
        lifter.clkm(modrm, 42, 48)
    else:
        lifter.clkm(modrm, 34, 40)


def do_string(lifter, opcode):
    """6C-6F, A4-A7, AA-AF sans répétition."""
    lifter.opcode = opcode
    STRING_HANDLERS[opcode](lifter)


def do_branch(lifter, opcode):
    """70-7F : JMP de MAME : 10 cycles si pris, sinon 4."""
    displacement = signed8(lifter.fetch())
    condition = lifter.held(condition_of(opcode), "condition")
    target_ip = (lifter.ip + displacement) & 0xFFFF
    lifter.control = Control("branch", ip=c16(target_ip), target=((lifter.cs << 4) + target_ip) & 0xFFFFF,
                             condition=condition)
    lifter.clk(select(condition, c32(10), c32(4)))


def do_group1(lifter, opcode):
    """80-83 : les huit opérations avec un immédiat (82 : octet, 83 : octet étendu sur 16 bits)."""
    modrm = lifter.fetch()
    name = ALU[(modrm >> 3) & 7]
    word = opcode in (0x81, 0x83)
    destination = lifter.get_rm16(modrm, "rm") if word else lifter.get_rm8(modrm, "rm")
    if opcode == 0x81:
        source = c16(lifter.fetchword())
    elif opcode == 0x83:
        source = c16(signed8(lifter.fetch()) & 0xFFFF)
    else:
        source = c8(lifter.fetch())
    if modrm >= 0xC0:
        lifter.clk(4)
    elif word:
        lifter.clk_parity(lifter.ea, *((17, 13) if name == "cmp" else (26, 18)))
    else:
        lifter.clk(13 if name == "cmp" else 18)
    result = lifter.alu("sub" if name == "cmp" else name, destination, source)
    if name != "cmp":
        (lifter.putback_rm16 if word else lifter.putback_rm8)(modrm, result)


def do_test(lifter, opcode):
    """84, 85 : TEST rm, reg (ANDB : AC effacé) ; A8, A9 : TEST acc, imm."""
    if opcode in (0x84, 0x85):
        modrm = lifter.fetch()
        if opcode == 0x84:
            source = lifter.read8((modrm >> 3) & 7)
            destination = lifter.get_rm8(modrm, "rm")
            lifter.alu("and", destination, source)
            lifter.clkm(modrm, 2, 10)
        else:
            source = reg16((modrm >> 3) & 7)
            destination = lifter.get_rm16(modrm, "rm")
            lifter.alu("and", destination, source)
            lifter.clkr(modrm, 2, 14, 10)
    elif opcode == 0xA8:
        lifter.alu("and", lifter.read8(0), c8(lifter.fetch()))
        lifter.clk(4)
    else:
        lifter.alu("and", reg16(AW), c16(lifter.fetchword()))
        lifter.clk(4)


def do_exchange(lifter, opcode):
    """86, 87 : XCH rm, reg."""
    modrm = lifter.fetch()
    number = (modrm >> 3) & 7
    if opcode == 0x86:
        source = lifter.held(lifter.read8(number), "reg")
        destination = lifter.held(lifter.get_rm8(modrm, "rm"), "rm")
        lifter.write8(number, destination)
        lifter.putback_rm8(modrm, source)
        lifter.clkm(modrm, 3, 18)
    else:
        source = lifter.held(reg16(number), "reg")
        destination = lifter.held(lifter.get_rm16(modrm, "rm"), "rm")
        lifter.write16(number, destination)
        lifter.putback_rm16(modrm, source)
        lifter.clkr(modrm, 3, 24, 16)


def do_move(lifter, opcode):
    """88-8B : MOV entre rm et registre."""
    modrm = lifter.fetch()
    number = (modrm >> 3) & 7
    if opcode == 0x88:
        lifter.put_rm8(modrm, lifter.held(lifter.read8(number), "reg"))
        lifter.clkm(modrm, 2, 9)
    elif opcode == 0x89:
        lifter.put_rm16(modrm, lifter.held(reg16(number), "reg"))
        lifter.clkr(modrm, 2, 13, 9)
    elif opcode == 0x8A:
        lifter.write8(number, lifter.get_rm8(modrm, "rm"))
        lifter.clkm(modrm, 2, 11)
    else:
        lifter.write16(number, lifter.get_rm16(modrm, "rm"))
        lifter.clkr(modrm, 2, 15, 11)


def do_move_from_segment(lifter, opcode):
    """8C : MOV rm, sreg ; un registre 4-7 ne fait rien (pas même lire le déplacement), sans cycle."""
    modrm = lifter.fetch()
    number = (modrm >> 3) & 7
    if number >= 4:
        lifter.invalid = "MOV Sreg - Invalid register"
        return
    lifter.put_rm16(modrm, reg16(SEGMENTS[number]))
    lifter.clkr(modrm, 2, 14, 10)


def do_ldea(lifter, opcode):
    """8D LDEA : m_EO dans le registre ; la forme registre ne fait rien."""
    modrm = lifter.fetch()
    if modrm >= 0xC0:
        lifter.invalid = "LDEA invalid mode"
    else:
        lifter.compute_ea(modrm)
        lifter.write16((modrm >> 3) & 7, lifter.eo)
    lifter.clk(4)


def do_move_to_segment(lifter, opcode):
    """8E : MOV sreg, rm ; un registre 4-7 lit l'opérande et ne fait rien d'autre."""
    modrm = lifter.fetch()
    value = lifter.get_rm16(modrm, "segment")
    lifter.clkr(modrm, 2, 15, 11)
    number = (modrm >> 3) & 7
    if number >= 4:
        lifter.invalid = "MOV Sreg - Invalid register"
        return
    lifter.write16(SEGMENTS[number], value)


def do_pop_rm(lifter, opcode):
    """8F : POP rm ; la pile est lue avant que l'adresse effective soit calculée."""
    modrm = lifter.fetch()
    value = lifter.pop("value")
    lifter.put_rm16(modrm, value)
    lifter.clk(21)


def do_nop(lifter, opcode):
    lifter.clk(3)


def do_exchange_aw(lifter, opcode):
    """91-97 : XCH AW, reg."""
    index = opcode & 7
    value = lifter.temp(reg16(index), "reg")
    lifter.write16(index, reg16(AW))
    lifter.write16(AW, value)
    lifter.clk(3)


def do_cvtbw(lifter, opcode):
    """98 CVTBW (CBW) : AH = FFh ou 0 selon le bit 7 de AL."""
    lifter.write8(4, select(ir.bit(lifter.read8(0), 7), c8(0xFF), c8(0)))
    lifter.clk(2)


def do_cvtwl(lifter, opcode):
    """99 CVTWL (CWD) : DW = FFFFh ou 0 selon le bit 7 de AH."""
    lifter.write16(DW, select(ir.bit(lifter.read8(4), 7), c16(0xFFFF), c16(0)))
    lifter.clk(4)


def do_call_far(lifter, opcode):
    """9A CALL seg:off."""
    offset = lifter.fetchword()
    segment = lifter.fetchword()
    lifter.push(reg16(PS))
    lifter.push(c16(lifter.next_ip))
    lifter.write16(PS, c16(segment))
    lifter.control = Control("call", ip=c16(offset), target=((segment << 4) + offset) & 0xFFFFF)
    lifter.clk_parity(reg16(SP), 29, 21)


def do_poll(lifter, opcode):
    """9B POLL : la ligne POLL de l'oracle est haute, il ne boucle pas."""
    lifter.clk(5)


def do_push_psw(lifter, opcode):
    lifter.push(lifter.temp(psw_value(lifter.cpu), "psw"))
    lifter.clk(8)


def expand_flags(lifter, value):
    """ExpandFlags : chaque drapeau à sa place ; MD = bit 15 ou m_em, donc 1 en mode natif (V35 : MD = bit 15, avec IBRK,
    F0 et F1)."""
    if lifter.cpu == "V35":
        for name in FLAGS_V35:
            lifter.set_flag(name, ir.bit(value, FLAG_BITS_V35[name]))
        return
    for name in FLAGS:
        if name == "md":
            lifter.set_flag("md", c1(1))
        else:
            lifter.set_flag(name, ir.bit(value, FLAG_BITS[name]))


def trap(lifter):
    """Le pas à pas de i_popf : si BRK, l'instruction suivante puis l'interruption 1 (nec_trap)."""
    if lifter.prefix_base is not None:
        lifter.effect("trap", c1(1), lifter.prefix_base)
    else:
        lifter.effect("trap", c1(0), c32(0))


def do_pop_psw(lifter, opcode):
    """9D POP PSW : ExpandFlags, 8 cycles, puis le pas à pas si BRK est mis."""
    value = lifter.pop("psw")
    expand_flags(lifter, value)
    lifter.clk(8)
    trap(lifter)


def do_sahf(lifter, opcode):
    """9E MOV PSW,AH : CY, P, AC, Z et S pris dans AH (masque D5h)."""
    ah = lifter.held(lifter.read8(4), "ah")
    for name in ("cy", "p", "ac", "z", "s"):
        lifter.set_flag(name, ir.bit(ah, FLAG_BITS[name]))
    if lifter.cpu == "V35":     # ExpandFlags((CompressFlags() & 0xFF00) | (AH & 0xD5)) : IBRK, F0 et F1 effacés, MD gardé
        for name in ("ibrk", "f0", "f1"):
            lifter.set_flag(name, c1(0))
    else:
        lifter.set_flag("md", c1(1))
    lifter.clk(3)


def do_lahf(lifter, opcode):
    """9F MOV AH,PSW : l'octet bas de CompressFlags (bit 1 à 1)."""
    lifter.write8(4, ir.trunc(psw_value(lifter.cpu), 8))
    lifter.clk(3)


def do_move_direct(lifter, opcode):
    """A0-A3 : MOV acc, [addr] et MOV [addr], acc (DS0, préfixe possible)."""
    offset = lifter.fetchword()
    address = lifter.memory(DS0, c16(offset))
    if opcode == 0xA0:
        lifter.write8(0, lifter.load(address, 8, "value"))
        lifter.clk(10)
    elif opcode == 0xA1:
        lifter.write16(AW, lifter.load(address, 16, "value"))
        lifter.clk_selon(offset, 14, 10)
    elif opcode == 0xA2:
        lifter.store(address, lifter.read8(0), 8)
        lifter.clk(9)
    else:
        lifter.store(address, reg16(AW), 16)
        lifter.clk_selon(offset, 13, 9)


def odd_even(value, odd, even):
    """'odd' si le bit 0 de 'value' (un décalage de 16 bits lu dans l'instruction) vaut 1, sinon 'even'."""
    if isinstance(value, Symbolique):
        return select(ir.bit(value.noeud(16), 0), c32(odd), c32(even))
    return odd if value & 1 else even


def do_move_immediate_register(lifter, opcode):
    """B0-BF : MOV reg, imm."""
    if opcode < 0xB8:
        lifter.write8(opcode & 7, c8(lifter.fetch()))
    else:
        lifter.write16(opcode & 7, c16(lifter.fetchword()))
    lifter.clk(4)


def do_return(lifter, opcode):
    """C2 RET imm16, C3 RET."""
    count = lifter.fetchword() if opcode == 0xC2 else None
    address = lifter.pop("return")
    if count is not None:
        lifter.add16(SP, count)
    lifter.control = Control("return", ip=address)
    lifter.clk(24 if opcode == 0xC2 else 19)


def do_load_pointer(lifter, opcode):
    """C4 MOV DS1,reg (LES) et C5 MOV DS0,reg (LDS) : le mot en rm, puis le segment par GetnextRMWord."""
    modrm = lifter.fetch()
    value = lifter.get_rm16(modrm, "offset")
    lifter.write16((modrm >> 3) & 7, value)
    lifter.write16(DS1 if opcode == 0xC4 else DS0, lifter.next_rm_word())
    lifter.clk_parity(lifter.ea if lifter.ea is not None else lifter.hidden_ea(), 26, 18)


def do_move_immediate_rm(lifter, opcode):
    """C6, C7 : MOV rm, imm ; l'adresse effective est calculée avant de lire l'immédiat. Le champ reg est
    ignoré."""
    modrm = lifter.fetch()
    if opcode == 0xC6:
        if modrm >= 0xC0:
            lifter.write8(modrm & 7, c8(lifter.fetch()))
        else:
            ea = lifter.compute_ea(modrm)
            lifter.store(bus(ea), c8(lifter.fetch()), 8)
        lifter.clk(4 if modrm >= 0xC0 else 11)
    else:
        if modrm >= 0xC0:
            lifter.write16(modrm & 7, c16(lifter.fetchword()))
        else:
            ea = lifter.compute_ea(modrm)
            lifter.store(bus(ea), c16(lifter.fetchword()), 16)
        lifter.clk(4 if modrm >= 0xC0 else 15)


def do_prepare(lifter, opcode):
    """C8 PREPARE (ENTER) : la boucle d'affichage déroulée (le niveau est un immédiat)."""
    size = lifter.fetch()
    lifter.clk(23)
    size |= lifter.fetch() << 8
    level = lifter.fetch()
    lifter.push(reg16(BP))
    lifter.write16(BP, reg16(SP))
    lifter.add16(SP, -size)
    for number in range(1, level):
        address = op("and", op("sub", op("add", lifter.default_base(SS), ir.zext(reg16(BP), 32)),
                               c32(number * 2)), c32(0xFFFFF))
        lifter.add16(SP, -2)
        value = lifter.load(address, 16, "display")
        lifter.store(lifter.stack(), value, 16)
        lifter.clk(16)
    if level:
        lifter.push(reg16(BP))


def do_dispose(lifter, opcode):
    """C9 DISPOSE (LEAVE)."""
    lifter.write16(SP, reg16(BP))
    lifter.write16(BP, lifter.pop("bp"))
    lifter.clk(8)


def do_return_far(lifter, opcode):
    """CA RETF imm16, CB RETF."""
    count = lifter.fetchword() if opcode == 0xCA else None
    address = lifter.pop("return")
    segment = lifter.pop("segment")
    lifter.write16(PS, segment)
    if count is not None:
        lifter.add16(SP, count)
    lifter.control = Control("return", ip=address)
    lifter.clk(32 if opcode == 0xCA else 29)


def do_break(lifter, opcode):
    """CC BRK 3, CD BRK imm8 : nec_interrupt, 50 cycles (plus les 8 de PUSH PSW)."""
    vector = 3 if opcode == 0xCC else lifter.fetch()
    lifter.effect("interrupt", c1(1), c8(vector), c16(lifter.next_ip))
    lifter.clk(50)


def do_brkv(lifter, opcode):
    """CE BRKV (INTO) : l'interruption 4 si V, 52 cycles, sinon 3."""
    overflow = lifter.held(flag("ov"), "ov")
    lifter.effect("interrupt", overflow, c8(VECTOR_BRKV), c16(lifter.next_ip))
    lifter.clk(select(overflow, c32(52), c32(3)))


def do_reti(lifter, opcode):
    """CF RETI : IP, PS, puis PSW comme POP PSW (son pas à pas compris), 39 + 8 cycles."""
    address = lifter.pop("return")
    segment = lifter.pop("segment")
    lifter.write16(PS, segment)
    value = lifter.pop("psw")
    expand_flags(lifter, value)
    lifter.clk_pour(0x9D, 8)         # i_popf : CLKS(12, 8, 5)
    lifter.control = Control("return", ip=address)
    # (un préfixe en cours garde la base capturée avant que PS change : son temporaire la tient)
    trap(lifter)
    lifter.clk(39)


def do_cvtbd(lifter, opcode):
    """D4 CVTBD (AAM) : l'octet lu est ignoré ; AH = AL / 10, AL = AL % 10 ; S, Z, P sur AW."""
    lifter.fetch()
    result = lifter.temp(ir.op("helper:cvtbd", (reg16(AW),), 16), "cvtbd")
    lifter.write16(AW, result)
    lifter.szp(result)
    lifter.clk(15)


def do_cvtdb(lifter, opcode):
    """D5 CVTDB (AAD) : l'octet lu est ignoré ; AL = AH * 10 + AL, AH = 0 ; S, Z, P sur AL."""
    lifter.fetch()
    result = lifter.temp(ir.op("helper:cvtdb", (reg16(AW),), 16), "cvtdb")
    lifter.write16(AW, result)
    lifter.szp(ir.trunc(result, 8))
    lifter.clk(7)


def do_setalc(lifter, opcode):
    """D6 SETALC (indéfini) : AL = FFh si CY, sinon 0."""
    lifter.invalid = "Undefined opcode (SETALC)"
    lifter.write8(0, select(flag("cy"), c8(0xFF), c8(0)))
    lifter.clk(3)


def do_trans(lifter, opcode):
    """D7 TRANS (XLAT) : AL = [DS0:(BW + AL) & FFFFh]."""
    offset = op("add", reg16(BW), ir.zext(lifter.read8(0), 16))
    lifter.write8(0, lifter.load(lifter.memory(DS0, offset), 8, "value"))
    lifter.clk(9)


def do_fpo1(lifter, opcode):
    """D8-DF FPO1 : lit un octet à l'adresse effective (forme mémoire), 2 cycles."""
    modrm = lifter.fetch()
    lifter.invalid = "Unimplemented floating point control"
    if modrm < 0xC0:
        lifter.get_rm8(modrm, "ignored")
    lifter.clk(2)


def do_loop(lifter, opcode):
    """E0 DBNZNE, E1 DBNZE, E2 DBNZ : CW - 1, puis le saut ; E3 BCWZ : saut si CW = 0."""
    displacement = signed8(lifter.fetch())
    target_ip = (lifter.ip + displacement) & 0xFFFF
    if opcode == 0xE3:
        condition = lifter.temp(lnot(reg16(CW)), "condition")
        lifter.clk(select(condition, c32(13), c32(5)))
    else:
        counter = lifter.temp(op("sub", reg16(CW), c16(1)), "counter")
        lifter.write16(CW, counter)
        going = ir.op("ne", (counter, c16(0)), 1)
        if opcode == 0xE0:
            going = land(lnot(flag("z")), going)
        elif opcode == 0xE1:
            going = land(flag("z"), going)
        condition = lifter.temp(going, "condition")
        taken = 13 if opcode == 0xE2 else 14
        lifter.clk(select(condition, c32(taken), c32(5)))
    lifter.control = Control("branch", ip=c16(target_ip), target=((lifter.cs << 4) + target_ip) & 0xFFFFF,
                             condition=condition)


def do_in_out(lifter, opcode):
    """E4-E7 (port immédiat de 8 bits) et EC-EF (port DW)."""
    if opcode in (0xE4, 0xE5, 0xE6, 0xE7):
        port = c16(lifter.fetch())
    else:
        port = reg16(DW)
    word = opcode & 1
    if opcode in (0xE4, 0xE5, 0xEC, 0xED):
        lifter.effect("port_in", port, c8(16 if word else 8))
    else:
        lifter.effect("port_out", port, reg16(AW) if word else lifter.read8(0))
    if opcode == 0xE4:
        lifter.clk(9)
    elif opcode in (0xE6, 0xEC, 0xEE):
        lifter.clk(8)
    elif opcode == 0xE5:
        lifter.clk_parity(port, 13, 9)
    else:
        lifter.clk_parity(port, 12, 8)


def do_call_near(lifter, opcode):
    """E8 CALL rel16."""
    displacement = lifter.fetchword()
    lifter.push(c16(lifter.next_ip))
    target_ip = (lifter.ip + displacement) & 0xFFFF
    lifter.control = Control("call", ip=c16(target_ip), target=((lifter.cs << 4) + target_ip) & 0xFFFFF)
    lifter.clk(24)


def do_jump(lifter, opcode):
    """E9 BR rel16, EA BR seg:off, EB BR rel8."""
    if opcode == 0xEA:
        offset = lifter.fetchword()
        segment = lifter.fetchword()
        lifter.write16(PS, c16(segment))
        lifter.control = Control("goto", ip=c16(offset), target=((segment << 4) + offset) & 0xFFFFF)
        lifter.clk(27)
        return
    if opcode == 0xE9:
        displacement = lifter.fetchword()
        cycles = 15
    else:
        displacement = signed8(lifter.fetch())
        cycles = 12
    target_ip = (lifter.ip + displacement) & 0xFFFF
    lifter.control = Control("goto", ip=c16(target_ip), target=((lifter.cs << 4) + target_ip) & 0xFFFFF)
    lifter.clk(cycles)


def do_halt(lifter, opcode):
    lifter.effect("halt")
    lifter.control = Control("halt")


def do_flag_operation(lifter, opcode):
    """F5 NOT1 CY, F8 CLR1 CY, F9 SET1 CY, FA DI, FB EI, FC CLR1 DIR, FD SET1 DIR : 2 cycles."""
    if opcode == 0xF5:
        lifter.set_flag("cy", lnot(flag("cy")))
    else:
        name, value = {0xF8: ("cy", 0), 0xF9: ("cy", 1), 0xFA: ("ie", 0), 0xFB: ("ie", 1), 0xFC: ("dir", 0),
                       0xFD: ("dir", 1)}[opcode]
        lifter.set_flag(name, c1(value))
    lifter.clk(2)


def do_group3(lifter, opcode):
    """F6, F7 : TEST, NOT, NEG, MULU, MUL, DIVU, DIV ; /1 lit l'opérande et ne fait rien."""
    modrm = lifter.fetch()
    word = opcode == 0xF7
    bits = 16 if word else 8
    operation = (modrm >> 3) & 7
    value = lifter.held(lifter.get_rm16(modrm, "rm") if word else lifter.get_rm8(modrm, "rm"), "operand")
    putback = lifter.putback_rm16 if word else lifter.putback_rm8
    if operation == 0:
        immediate = c16(lifter.fetchword()) if word else c8(lifter.fetch())
        result = lifter.temp(op("and", value, immediate), "and")
        lifter.set_flag("cy", c1(0))
        lifter.set_flag("ov", c1(0))
        lifter.szp(result)
        lifter.clk(4 if modrm >= 0xC0 else 11)
    elif operation == 1:
        lifter.invalid = f"Undefined opcode 0x{opcode:02x} 0x08"
    elif operation == 2:
        putback(modrm, ir.op("not", (value,), bits))
        lifter.clk(2 if modrm >= 0xC0 else 16)
    elif operation == 3:
        lifter.set_flag("cy", ir.op("ne", (value, ir.const(0, bits)), 1))
        result = lifter.temp(ir.op("neg", (value,), bits), "neg")
        lifter.szp(result)
        putback(modrm, result)
        lifter.clk(2 if modrm >= 0xC0 else 16)
    elif operation in (4, 5):
        signed = operation == 5
        extend = ir.sext if signed else ir.zext
        if word:
            product = lifter.temp(op("mul", extend(reg16(AW), 32), extend(value, 32)), "product")
            lifter.write16(AW, ir.trunc(product, 16))
            high = lifter.temp(ir.trunc(op("shr", product, c8(16)), 16), "high")
            lifter.write16(DW, high)
        else:
            product = lifter.temp(op("mul", extend(lifter.read8(0), 16), extend(value, 16)), "product")
            lifter.write16(AW, product)
            high = ir.trunc(op("shr", product, c8(8)), 8)
        lifter.clkm(modrm, *((47, 53) if signed else (30, 36)))
        overflow = ir.op("ne", (high, ir.const(0, high.bits)), 1)
        lifter.set_flag("cy", overflow)
        lifter.set_flag("ov", overflow)
    else:
        signed = operation == 7
        name = ("div" if signed else "divu") + str(bits)
        if word:
            args = (lifter.held(reg16(DW), "dw"), lifter.held(reg16(AW), "aw"), value)
        else:
            args = (lifter.held(reg16(AW), "aw"), value)
        good = lifter.temp(ir.op(f"helper:{name}_ok", args, 1), "ok")
        if lifter.cpu == "V33":
            # V33 : pas de CY = V = !overflow (has_div_quirk faux), et le quotient tronqué et le reste sont écrits
            # même sur un débordement (necmacro.h : « || m_chip_type == V33_TYPE ») ; pas de division par zéro
            nonzero = lifter.temp(ir.op("ne", (value, ir.const(0, value.bits)), 1), "nonzero")
            written = nonzero
            # seule la division par zéro touche CY et V (« m_CarryVal = m_OverVal = 0 » avant l'interruption)
            lifter.set_flag("cy", ir.op("and", (flag("cy"), nonzero), 1))
            lifter.set_flag("ov", ir.op("and", (flag("ov"), nonzero), 1))
        else:
            lifter.set_flag("cy", good)
            lifter.set_flag("ov", good)
            written = good
        lifter.effect("interrupt", lnot(good), c8(VECTOR_DIVIDE), c16(lifter.next_ip))
        if word:
            result = lifter.temp(ir.op(f"helper:{name}", args, 32), "quotient")
            lifter.write16(AW, select(written, ir.trunc(result, 16), reg16(AW)))
            lifter.write16(DW, select(written, ir.trunc(op("shr", result, c8(16)), 16), reg16(DW)))
        else:
            result = lifter.temp(ir.op(f"helper:{name}", args, 16), "quotient")
            lifter.write16(AW, select(written, result, reg16(AW)))
        lifter.clkm(modrm, *((43, 49) if signed else (25, 31)))


def do_group4(lifter, opcode):
    """FE : INC et DEC d'un octet ; /2-/7 lisent l'opérande et ne font rien."""
    modrm = lifter.fetch()
    value = lifter.held(lifter.get_rm8(modrm, "rm"), "value")
    operation = (modrm >> 3) & 7
    if operation > 1:
        lifter.invalid = "FE Pre with unimplemented mod"
        return
    increment = operation == 0
    result = lifter.temp(op("add" if increment else "sub", value, c8(1)), "inc" if increment else "dec")
    lifter.set_flag("ov", ir.op("eq", (value, c8(0x7F if increment else 0x80)), 1))
    lifter.set_flag("ac", ir.bit(op("xor", op("xor", result, value), c8(1)), 4))
    lifter.szp(result)
    lifter.putback_rm8(modrm, result)
    lifter.clkm(modrm, 2, 16)


def do_group5(lifter, opcode):
    """FF : INC, DEC, CALL, CALL far, BR, BR far, PUSH ; /7 lit l'opérande et ne fait rien."""
    modrm = lifter.fetch()
    value = lifter.held(lifter.get_rm16(modrm, "rm"), "value")
    operation = (modrm >> 3) & 7
    if operation in (0, 1):
        increment = operation == 0
        result = lifter.temp(op("add" if increment else "sub", value, c16(1)), "inc" if increment else "dec")
        lifter.set_flag("ov", ir.op("eq", (value, c16(0x7FFF if increment else 0x8000)), 1))
        lifter.set_flag("ac", ir.bit(op("xor", op("xor", result, value), c16(1)), 4))
        lifter.szp(result)
        lifter.putback_rm16(modrm, result)
        lifter.clkm(modrm, 2, 16)
    elif operation == 2:
        lifter.push(c16(lifter.next_ip))
        lifter.control = Control("call", ip=value)
        lifter.clk(16 if modrm >= 0xC0 else 20)
    elif operation == 3:
        old_segment = lifter.temp(reg16(PS), "ps")
        lifter.write16(PS, lifter.next_rm_word())
        lifter.push(old_segment)
        lifter.push(c16(lifter.next_ip))
        lifter.control = Control("call", ip=value)
        lifter.clk(16 if modrm >= 0xC0 else 26)
    elif operation == 4:
        lifter.control = Control("jump", ip=value)
        lifter.clk(13)
    elif operation == 5:
        lifter.write16(PS, lifter.next_rm_word())
        lifter.control = Control("jump", ip=value)
        lifter.clk(15)
    elif operation == 6:
        lifter.push(value)
        lifter.clk(4)
    else:
        lifter.invalid = "FF Pre with unimplemented mod"


# ---- décalages et rotations (C0, C1, D0-D3) ----

def shift_by_count(lifter, modrm, word, value, count, constant):
    """Le décalage ou la rotation de 'value' par 'count' (8 bits ; 'constant' : sa valeur quand elle est connue),
    comme i_rotshft_bd8, i_rotshft_wd8, i_rotshft_bcl et i_rotshft_wcl : rien du tout pour un compte nul."""
    bits = 16 if word else 8
    operation = (modrm >> 3) & 7
    names = ("rol", "ror", "rolc", "rorc", "shl", "shr", None, "shra")
    name = names[operation]
    if name is None:
        lifter.invalid = f"Undefined opcode 0x{lifter.opcode:02x} 0x30 (SHLA)"
        return
    if constant == 0:
        return
    nonzero = None if constant is not None else lifter.temp(ir.op("ne", (count, c8(0)), 1), "shifted")

    def keep(new, old):
        return new if nonzero is None else select(nonzero, new, old)

    if name in ("rol", "ror", "rolc", "rorc"):
        carry = lifter.held(flag("cy"), "carry")
        args = (value, count, carry)
        result = lifter.temp(ir.op(f"helper:{name}{bits}", args, bits), name)
        lifter.set_flag("cy", ir.op(f"helper:{name}{bits}_cy", args, 1))
        lifter.clk(ir.zext(count, 32))
    else:
        wide = ir.zext(value, 32) if name != "shra" else ir.sext(value, 32)
        if name == "shl":
            shifted = lifter.temp(op("shl", wide, count), "shifted")
            carry_out = ir.bit(shifted, bits)
            result = lifter.temp(ir.trunc(shifted, bits), "shl")
        else:
            before = lifter.temp(op("shr" if name == "shr" else "sar", wide, op("sub", count, c8(1))), "shifted")
            carry_out = ir.bit(before, 0)
            if name == "shr":
                result = lifter.temp(ir.trunc(op("shr", before, c8(1)), bits), "shr")
            else:
                result = lifter.temp(ir.trunc(op("sar", ir.sext(ir.trunc(before, bits), 32), c8(1)), bits), "shra")
        lifter.set_flag("cy", keep(carry_out, flag("cy")))
        lifter.set_flag("s", keep(ir.bit(result, bits - 1), flag("s")))
        lifter.set_flag("z", keep(lnot(result), flag("z")))
        lifter.set_flag("p", keep(parity(result), flag("p")))
        lifter.clk(ir.zext(count, 32))
    if modrm >= 0xC0:
        if nonzero is None:
            (lifter.write16 if word else lifter.write8)(modrm & 7, result)
        else:
            old = reg16(modrm & 7) if word else lifter.read8(modrm & 7)
            (lifter.write16 if word else lifter.write8)(modrm & 7, select(nonzero, result, old))
    elif nonzero is None:
        lifter.store(bus(lifter.ea), result, bits)
    else:
        lifter.effect("store_if", nonzero, bus(lifter.ea), result)


def do_shift_count(lifter, opcode):
    """C0, C1 (compte immédiat), D2, D3 (compte CL)."""
    modrm = lifter.fetch()
    word = opcode & 1
    value = lifter.held(lifter.get_rm16(modrm, "rm") if word else lifter.get_rm8(modrm, "rm"), "value")
    if opcode in (0xC0, 0xC1):
        constant = lifter.fetch()
        count = c8(constant)
        if isinstance(constant, Symbolique):
            constant = None             # (gabarit : le compte n'est connu qu'à l'exécution, comme celui de CL)
    else:
        constant = None
        count = lifter.held(lifter.read8(1), "count")
    lifter.clkm(modrm, 7, 19)
    shift_by_count(lifter, modrm, word, value, count, constant)


def do_shift_one(lifter, opcode):
    """D0, D1 : par 1 ; V = le bit haut de (source ^ résultat), 0 pour SHRA."""
    modrm = lifter.fetch()
    word = opcode & 1
    bits = 16 if word else 8
    top = bits - 1
    value = lifter.held(lifter.get_rm16(modrm, "rm") if word else lifter.get_rm8(modrm, "rm"), "value")
    lifter.clkm(modrm, 6, 16)
    operation = (modrm >> 3) & 7
    one = c8(1)
    if operation == 6:
        lifter.invalid = f"Undefined opcode 0x{opcode:02x} 0x30 (SHLA)"
        return
    if operation == 0:
        result = op("or", op("shl", value, one), op("shr", value, c8(top)))
        carry = ir.bit(value, top)
    elif operation == 1:
        result = op("or", op("shr", value, one), op("shl", value, c8(top)))
        carry = ir.bit(value, 0)
    elif operation == 2:
        result = op("or", op("shl", value, one), ir.zext(flag("cy"), bits))
        carry = ir.bit(value, top)
    elif operation == 3:
        result = op("or", op("shr", value, one), op("shl", ir.zext(flag("cy"), bits), c8(top)))
        carry = ir.bit(value, 0)
    elif operation == 4:
        result = op("shl", value, one)
        carry = ir.bit(value, top)
    elif operation == 5:
        result = op("shr", value, one)
        carry = ir.bit(value, 0)
    else:
        result = op("sar", value, one)
        carry = ir.bit(value, 0)
    result = lifter.temp(result, ("rol", "ror", "rolc", "rorc", "shl", "shr", "", "shra")[operation])
    lifter.set_flag("cy", carry)
    if operation >= 4:
        lifter.szp(result)
        lifter.clk(1)
    lifter.set_flag("ov", c1(0) if operation == 7 else ir.bit(op("xor", value, result), top))
    (lifter.putback_rm16 if word else lifter.putback_rm8)(modrm, result)


# ---- 0F : les instructions propres aux NEC ----

def do_nec(lifter, opcode):
    """0F xx : i_pre_nec."""
    second = lifter.fetch()
    lifter.opcode = 0x0F00 | second
    handler = NEC_HANDLERS.get(second)
    if handler is None:
        lifter.invalid = "Unknown V20 instruction"
        return
    handler(lifter, second)


def bit_operand(lifter, word):
    """BITOP_BYTE et BITOP_WORD : (ModRM, valeur lue)."""
    modrm = lifter.fetch()
    if word:
        return modrm, lifter.held(lifter.get_rm16(modrm, "rm"), "value")
    return modrm, lifter.held(lifter.get_rm8(modrm, "rm"), "value")


def do_bit_operation(lifter, second):
    """0F 10-1F : TEST1, CLR1, SET1, NOT1, le numéro du bit dans CL (10-17) ou en immédiat (18-1F)."""
    word = second & 1
    bits = 16 if word else 8
    modrm, value = bit_operand(lifter, word)
    kind = (second >> 1) & 3            # 0 TEST1, 1 CLR1, 2 SET1, 3 NOT1
    if second < 0x18:
        lifter.clk((3, 5, 4, 4)[kind])
        number = op("and", lifter.read8(1), c8(bits - 1))
    else:
        lifter.clk((4, 6, 5, 5)[kind])
        number = c8(lifter.fetch() & (bits - 1))
    number = lifter.held(number, "bit")
    mask = op("shl", ir.const(1, bits), number)
    if kind == 0:
        lifter.set_flag("z", lnot(op("and", value, mask)))
        lifter.set_flag("cy", c1(0))
        lifter.set_flag("ov", c1(0))
        return
    if kind == 1:
        result = op("and", value, ir.op("not", (mask,), bits))
    elif kind == 2:
        result = op("or", value, mask)
    else:
        result = op("xor", value, mask)
    result = lifter.temp(result, ("", "clr1", "set1", "not1")[kind])
    (lifter.putback_rm16 if word else lifter.putback_rm8)(modrm, result)


def do_decimal_string(lifter, second):
    """0F 20 ADD4S, 0F 22 SUB4S, 0F 26 CMP4S : 7 cycles, plus 19 par octet (effet)."""
    name = {0x20: "add4s", 0x22: "sub4s", 0x26: "cmp4s"}[second]
    lifter.effect(name, lifter.default_base(DS0))
    lifter.clk(7)


def do_rotate4(lifter, second):
    """0F 28 ROL4, 0F 2A ROR4 : les quartets de rm et le quartet bas de AL."""
    modrm = lifter.fetch()
    value = lifter.held(lifter.get_rm8(modrm, "rm"), "value")
    al = lifter.held(lifter.read8(0), "al")
    if second == 0x28:
        wide = lifter.temp(op("or", op("shl", ir.zext(value, 16), c8(4)), ir.zext(op("and", al, c8(0x0F)), 16)),
                           "rol4")
        lifter.write8(0, op("or", op("and", al, c8(0xF0)), op("and", ir.trunc(op("shr", wide, c8(8)), 8), c8(0x0F))))
        lifter.putback_rm8(modrm, ir.trunc(wide, 8))
        lifter.clkm(modrm, 13, 28)
    else:
        lifter.write8(0, op("or", op("and", al, c8(0xF0)), op("and", value, c8(0x0F))))
        lifter.putback_rm8(modrm, op("or", op("shl", op("and", al, c8(0x0F)), c8(4)), op("shr", value, c8(4))))
        lifter.clkm(modrm, 17, 32)


def do_bit_field(lifter, second):
    """0F 31 INS reg,reg, 0F 33 EXT reg,reg, 0F 39 INS reg,imm4, 0F 3B EXT reg,imm4."""
    modrm = lifter.fetch()
    insert = second in (0x31, 0x39)
    if second in (0x31, 0x33):
        offset = lifter.read8(modrm & 7)
        length = op("add", op("and", lifter.read8((modrm >> 3) & 7), c8(0x0F)), c8(1))
    else:
        offset = lifter.get_rm8(modrm, "offset")
        length = c8((lifter.fetch() & 0x0F) + 1)
    offset = lifter.held(op("and", offset, c8(0x0F)), "offset")
    length = lifter.held(length, "length")
    pointer = IY if insert else IX
    odd = lifter.temp(ir.bit(reg16(pointer), 0), "odd")
    if insert:
        lifter.effect("ins", offset, length)
    else:
        lifter.effect("ext", offset, length, lifter.default_base(DS0))
    lifter.put_rm8(modrm, op("and", op("add", offset, length), c8(0x0F)))
    cycles = {0x31: (113, 117), 0x33: (59, 55), 0x39: (103, 87), 0x3B: (52, 44)}[second]
    lifter.clk(select(odd, c32(cycles[0]), c32(cycles[1])))


def do_v33_only(lifter, second):
    """0F E0 BRKXA, 0F F0 RETXA : propres au V33, 12 cycles et rien d'autre."""
    if lifter.cpu != "V33":
        lifter.invalid = "XA instruction is V33 exclusive"
        lifter.clk(12)
        return
    # V33 : BRKXA(xa) = nec_brk(fetch()) puis m_xa = xa, 12 cycles ; nec_brk n'empile rien sur un V33
    vector = lifter.fetch()
    lifter.effect("brkxa", c8(vector), c1(1 if second == 0xE0 else 0))
    lifter.clk(12)


def do_brkem(lifter, second):
    """0F FF BRKEM : nec_brk (le V30 passe en mode 8080), 50 cycles plus les 8 de PUSH PSW."""
    if lifter.cpu == "V33":     # BRKEM n'existe pas sur V33 : MAME l'écrit au journal sans lire l'octet suivant
        lifter.clk(50)
        return
    vector = lifter.fetch()
    lifter.effect("brkem", c8(vector), c16(lifter.next_ip))
    lifter.clk(50)


NEC_HANDLERS = {second: do_bit_operation for second in range(0x10, 0x20)}
NEC_HANDLERS.update({0x20: do_decimal_string, 0x22: do_decimal_string, 0x26: do_decimal_string,
                     0x28: do_rotate4, 0x2A: do_rotate4, 0x31: do_bit_field, 0x33: do_bit_field,
                     0x39: do_bit_field, 0x3B: do_bit_field, 0xE0: do_v33_only, 0xF0: do_v33_only,
                     0xFF: do_brkem})


# ---- les chaînes, un tour (i_movsb...) ----

def string_insb(lifter, bits):
    address = linear(segment_base(DS1), reg16(IY))
    lifter.effect("port_in_memory", reg16(DW), address, c8(bits))
    lifter.advance(IY, bits)


def string_outsb(lifter, bits):
    value = lifter.load(lifter.memory(DS0, reg16(IX)), bits, "value")
    lifter.effect("port_out", reg16(DW), value)
    lifter.advance(IX, bits)


def string_movs(lifter, bits):
    value = lifter.load(lifter.memory(DS0, reg16(IX)), bits, "value")
    lifter.store(linear(segment_base(DS1), reg16(IY)), value, bits)
    lifter.advance(IY, bits)
    lifter.advance(IX, bits)


def string_cmps(lifter, bits):
    source = lifter.load(linear(segment_base(DS1), reg16(IY)), bits, "source")
    destination = lifter.load(lifter.memory(DS0, reg16(IX)), bits, "destination")
    lifter.alu("sub", destination, source)
    lifter.advance(IY, bits)
    lifter.advance(IX, bits)


def string_stos(lifter, bits):
    value = reg16(AW) if bits == 16 else lifter.read8(0)
    lifter.store(linear(segment_base(DS1), reg16(IY)), value, bits)
    lifter.advance(IY, bits)


def string_lods(lifter, bits):
    value = lifter.load(lifter.memory(DS0, reg16(IX)), bits, "value")
    if bits == 16:
        lifter.write16(AW, value)
    else:
        lifter.write8(0, value)
    lifter.advance(IX, bits)


def string_scas(lifter, bits):
    source = lifter.load(linear(segment_base(DS1), reg16(IY)), bits, "source")
    destination = reg16(AW) if bits == 16 else lifter.read8(0)
    lifter.alu("sub", destination, source)
    lifter.advance(IY, bits)


def string_handler(function, bits, cycles):
    """Un tour de chaîne et ses cycles : un nombre, ou (registre, impair, pair) pour CLKW après le tour."""
    def handler(lifter):
        function(lifter, bits)
        if isinstance(cycles, int):
            lifter.clk(cycles)
        else:
            register, odd, even = cycles
            lifter.clk_parity(reg16(register), odd, even)
    return handler


STRING_HANDLERS = {
    0x6C: string_handler(string_insb, 8, 8), 0x6D: string_handler(string_insb, 16, 10),
    0x6E: string_handler(string_outsb, 8, 8), 0x6F: string_handler(string_outsb, 16, 10),
    0xA4: string_handler(string_movs, 8, 8), 0xA5: string_handler(string_movs, 16, 16),
    0xA6: string_handler(string_cmps, 8, 14), 0xA7: string_handler(string_cmps, 16, 14),
    0xAA: string_handler(string_stos, 8, 4), 0xAB: string_handler(string_stos, 16, (IY, 8, 4)),
    0xAC: string_handler(string_lods, 8, 4), 0xAD: string_handler(string_lods, 16, (IX, 8, 4)),
    0xAE: string_handler(string_scas, 8, 4), 0xAF: string_handler(string_scas, 16, (IY, 8, 4)),
}


# ---- la table des opcodes (s_nec_instruction) ----

HANDLERS = [None] * 256
for _code in range(0x40):
    if _code & 7 < 6:
        HANDLERS[_code] = do_alu
HANDLERS[0x06] = HANDLERS[0x0E] = HANDLERS[0x16] = HANDLERS[0x1E] = do_push_segment
HANDLERS[0x07] = HANDLERS[0x17] = HANDLERS[0x1F] = do_pop_segment
HANDLERS[0x0F] = do_nec
for _code in SEGMENT_PREFIXES:
    HANDLERS[_code] = do_segment_prefix
HANDLERS[0x27] = HANDLERS[0x2F] = do_adjust4
HANDLERS[0x37] = HANDLERS[0x3F] = do_adjustb
for _code in range(0x40, 0x50):
    HANDLERS[_code] = do_inc_dec_word
for _code in range(0x50, 0x58):
    HANDLERS[_code] = do_push_register
for _code in range(0x58, 0x60):
    HANDLERS[_code] = do_pop_register
HANDLERS[0x60] = do_pusha
HANDLERS[0x61] = do_popa
HANDLERS[0x62] = do_chkind
HANDLERS[0x63] = HANDLERS[0x66] = HANDLERS[0x67] = HANDLERS[0xF1] = do_invalid
for _code in REPEATS:
    HANDLERS[_code] = do_repeat
HANDLERS[0x68] = HANDLERS[0x6A] = do_push_immediate
HANDLERS[0x69] = HANDLERS[0x6B] = do_multiply_immediate
for _code in STRINGS:
    HANDLERS[_code] = do_string
for _code in range(0x70, 0x80):
    HANDLERS[_code] = do_branch
for _code in range(0x80, 0x84):
    HANDLERS[_code] = do_group1
HANDLERS[0x84] = HANDLERS[0x85] = HANDLERS[0xA8] = HANDLERS[0xA9] = do_test
HANDLERS[0x86] = HANDLERS[0x87] = do_exchange
for _code in range(0x88, 0x8C):
    HANDLERS[_code] = do_move
HANDLERS[0x8C] = do_move_from_segment
HANDLERS[0x8D] = do_ldea
HANDLERS[0x8E] = do_move_to_segment
HANDLERS[0x8F] = do_pop_rm
HANDLERS[0x90] = do_nop
for _code in range(0x91, 0x98):
    HANDLERS[_code] = do_exchange_aw
HANDLERS[0x98] = do_cvtbw
HANDLERS[0x99] = do_cvtwl
HANDLERS[0x9A] = do_call_far
HANDLERS[0x9B] = do_poll
HANDLERS[0x9C] = do_push_psw
HANDLERS[0x9D] = do_pop_psw
HANDLERS[0x9E] = do_sahf
HANDLERS[0x9F] = do_lahf
for _code in range(0xA0, 0xA4):
    HANDLERS[_code] = do_move_direct
for _code in range(0xB0, 0xC0):
    HANDLERS[_code] = do_move_immediate_register
HANDLERS[0xC0] = HANDLERS[0xC1] = HANDLERS[0xD2] = HANDLERS[0xD3] = do_shift_count
HANDLERS[0xD0] = HANDLERS[0xD1] = do_shift_one
HANDLERS[0xC2] = HANDLERS[0xC3] = do_return
HANDLERS[0xC4] = HANDLERS[0xC5] = do_load_pointer
HANDLERS[0xC6] = HANDLERS[0xC7] = do_move_immediate_rm
HANDLERS[0xC8] = do_prepare
HANDLERS[0xC9] = do_dispose
HANDLERS[0xCA] = HANDLERS[0xCB] = do_return_far
HANDLERS[0xCC] = HANDLERS[0xCD] = do_break
HANDLERS[0xCE] = do_brkv
HANDLERS[0xCF] = do_reti
HANDLERS[0xD4] = do_cvtbd
HANDLERS[0xD5] = do_cvtdb
HANDLERS[0xD6] = do_setalc
HANDLERS[0xD7] = do_trans
for _code in range(0xD8, 0xE0):
    HANDLERS[_code] = do_fpo1
for _code in range(0xE0, 0xE4):
    HANDLERS[_code] = do_loop
for _code in (0xE4, 0xE5, 0xE6, 0xE7, 0xEC, 0xED, 0xEE, 0xEF):
    HANDLERS[_code] = do_in_out
HANDLERS[0xE8] = do_call_near
HANDLERS[0xE9] = HANDLERS[0xEA] = HANDLERS[0xEB] = do_jump
HANDLERS[0xF0] = do_buslock
HANDLERS[0xF4] = do_halt
for _code in (0xF5, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD):
    HANDLERS[_code] = do_flag_operation
HANDLERS[0xF6] = HANDLERS[0xF7] = do_group3
HANDLERS[0xFE] = do_group4
HANDLERS[0xFF] = do_group5
assert all(handler is not None for handler in HANDLERS)


# ---- le V35 (L3 du V35) : le V30 de MAME à trois opcodes près (necinstr.h contre v25instr.h : 0F, 63 et F1), plus ce
# que v25.cpp change : PSW et ses drapeaux (psw_value, expand_flags), l'entrée en interruption (le mode MF), le
# déchiffrement des opcodes (Lifter.fetchop) ----

def do_brkn(lifter, opcode):
    """63 BRKN imm8 (V35) : nec_interrupt(fetch(), BRKN), mode natif ; CLKS(50, 50, 24), 50 cycles pour le V30."""
    vector = lifter.fetch()
    lifter.effect("interrupt_mode", c8(vector), c16(lifter.next_ip), c1(1))
    lifter.clk(50)


def do_brks(lifter, opcode):
    """F1 BRKS imm8 (V35) : mode sécurisé (MF = 0, quand une table existe) ; 50 cycles."""
    vector = lifter.fetch()
    lifter.effect("interrupt_mode", c8(vector), c16(lifter.next_ip), c1(0))
    lifter.clk(50)


def do_v25_unmodeled(lifter, second):
    """0F 25 MOVSPA, 2D BRKCS, 91 RETRBI, 94 TSKSW, 95 MOVSPB : les banques de registres du V25/V35 (la RAM interne). Leo
    n'en exécute pas (à mesurer par la couverture) : refusées, jamais remplacées en silence."""
    lifter.non_modelise = f"0F {second:02X} : instruction de banque de registres du V25/V35"
    if second in (0x2D, 0x94, 0x95):
        lifter.fetch()      # GetRB : le ModRM
    lifter.clk(1)


def do_fint(lifter, second):
    """0F 92 FINT : efface le bit le plus bas de ISPR (l'effet « fint » : le runtime tient ISPR), 2 cycles, puis aucune
    interruption avant l'instruction suivante."""
    lifter.effect("fint")
    lifter.clk(2)


def do_v25_modrm_only(lifter, second):
    """0F 31 et 0F 33 : « Unimplemented bitfield » : le ModRM est lu, rien d'autre."""
    lifter.fetch()


def do_stop(lifter, second):
    """0F 9E STOP : m_icount = 0 (la tranche s'arrête) ; l'oracle d'un pas ne finit pas : exclu."""
    lifter.non_modelise = "0F 9E STOP : le cœur s'arrête"


def do_nec_v35(lifter, opcode):
    """0F xx : i_pre_v25 (v25instr.hxx). Comme i_pre_nec pour 10-2A ; en plus MOVSPA, BRKCS, RETRBI, FINT, TSKSW, MOVSPB,
    STOP ; pas de INS, EXT, BRKEM, BRKXA, RETXA (« Unknown V25 instruction » : seul le second octet est lu)."""
    second = lifter.fetch()
    lifter.opcode = 0x0F00 | second
    handler = NEC_HANDLERS_V35.get(second)
    if handler is None:
        lifter.invalid = "Unknown V25 instruction"
        return
    handler(lifter, second)


NEC_HANDLERS_V35 = {second: handler for second, handler in NEC_HANDLERS.items()
                    if second in range(0x10, 0x20) or second in (0x20, 0x22, 0x26, 0x28, 0x2A)}
NEC_HANDLERS_V35.update({0x25: do_v25_unmodeled, 0x2D: do_v25_unmodeled, 0x91: do_v25_unmodeled, 0x94: do_v25_unmodeled,
                         0x95: do_v25_unmodeled, 0x92: do_fint, 0x31: do_v25_modrm_only, 0x33: do_v25_modrm_only,
                         0x9E: do_stop})
HANDLERS_V35 = list(HANDLERS)
HANDLERS_V35[0x0F] = do_nec_v35
HANDLERS_V35[0x63] = do_brkn
HANDLERS_V35[0xF1] = do_brks
