# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos, ArcRecomp
"""
Nom :         emit_c.py
Description : écrit en C les expressions et les instructions de l'IR du V30 (v30/lift.py), pour le programme
              traduit (v30/translate.py) et son runtime (irem-m72 : include/irem/v30.h)
Version :     0.1.0
Créé :        09-12-2026
Modifié :     09-12-2026
Auteur :      ArcRecomp (sur le modèle de v60/emit_c.py de Sebastian Toyos)

Chaque valeur de 32 bits au plus est portée par un uint32_t dont les bits au-dessus de sa largeur sont nuls (64 bits :
uint64_t), comme dans v60/emit_c.py ; chaque opérateur coupe son résultat à sa largeur. Le sens de chaque opérateur
est celui de v30/interpreter.py, qui a passé la porte de P3 contre le cœur NEC de MAME :
- shl, shr, sar comptent modulo 32 (modulo 64 pour une valeur de 64 bits), le décalage de x86-64 sous le C++ de
  MAME ; v30_shl32, v30_shr32 et v30_sar32 (v30.h) le font sans comportement indéfini ;
- parity vaut 1 quand l'octet bas a un nombre pair de bits à 1 ;
- carry_add, overflow_add, carry_sub, overflow_sub prennent (a, b, retenue) à la largeur des opérandes ;
- les helpers (helper:NOM) sont les fonctions v30_h_NOM de v30.h, définies comme celles de l'interprète.

Les registres sont les champs de la variable globale v30 (v30.aw, v30.cw... v30.ds0, dans l'ordre du lift), les
drapeaux aussi (v30.cy, v30.p, v30.ac, v30.z, v30.s, v30.brk, v30.ie, v30.dir, v30.ov, v30.md). La mémoire passe
par V30_LIRE8, V30_LIRE16, V30_ECRIRE8 et V30_ECRIRE16 (le bus de la carte, avec ses écoutes). Les effets ne sont pas
écrits ici : v30/translate.py les écrit, parce que plusieurs changent le flot.
"""
from v60 import ir

from . import lift

UNSIGNED = {1: "uint32_t", 8: "uint8_t", 16: "uint16_t", 32: "uint32_t", 64: "uint64_t"}
SIGNED = {8: "int8_t", 16: "int16_t", 32: "int32_t", 64: "int64_t"}
CARRIER = {1: "uint32_t", 8: "uint32_t", 16: "uint32_t", 32: "uint32_t", 64: "uint64_t"}

# les helpers de l'IR et leur nombre d'arguments
HELPERS = {
    "adj4a": 3, "adj4a_cy": 3, "adj4a_ac": 3, "adj4s": 3, "adj4s_cy": 3, "adj4s_ac": 3,
    "adjba": 2, "adjba_cy": 2, "adjbs": 2, "adjbs_cy": 2,
    "cvtbd": 1, "cvtdb": 1,
    "divu8": 2, "divu8_ok": 2, "div8": 2, "div8_ok": 2, "divu16": 3, "divu16_ok": 3, "div16": 3, "div16_ok": 3,
}
for _rotation in ("rol", "ror", "rolc", "rorc"):
    for _bits in (8, 16):
        HELPERS[f"{_rotation}{_bits}"] = 3
        HELPERS[f"{_rotation}{_bits}_cy"] = 3


class Unsupported(Exception):
    """Ce que le C du V30 ne sait pas écrire (le traducteur refuse l'instruction, jamais en silence)."""


def literal(value, bits):
    if bits == 64:
        return f"0x{value:X}ull"
    return f"0x{value:X}u"


class Printer:
    def __init__(self, temp_names=None):
        self.temp_names = temp_names or {}

    # ---- expressions ----

    def register(self, index):
        return f"v30.{lift.NAMES[index]}"

    def expr(self, node):
        if isinstance(node, ir.Const):
            return literal(node.value, node.bits)
        if isinstance(node, ir.Reg):
            if node.bits != 16:
                raise Unsupported(f"registre de {node.bits} bits")
            return self.register(node.index)
        if isinstance(node, ir.Flag):
            return f"v30.{node.name}"
        if isinstance(node, ir.Temp):
            return self.temp_names.get(node.name, node.name)
        if isinstance(node, ir.Load):
            if node.bits not in (8, 16):
                raise Unsupported(f"lecture de {node.bits} bits")
            return f"V30_LIRE{node.bits}({self.expr(node.address)})"
        if isinstance(node, ir.Op):
            return self.operator(node)
        raise Unsupported(f"pas une expression : {node!r}")

    def wide(self, node):
        text = self.expr(node)
        if node.bits == 64 or isinstance(node, (ir.Const, ir.Temp)):
            return text
        # un registre (uint16_t) ou un drapeau (uint8_t) serait promu en int : jamais d'arithmétique signée
        return f"(uint32_t)({text})"

    def signed(self, node, bits):
        return f"({SIGNED[bits]})({UNSIGNED[bits]})({self.expr(node)})"

    def cut(self, text, bits):
        if bits in (32, 64):
            return f"({UNSIGNED[bits]})({text})"
        if bits == 1:
            return f"(({text}) & 1u)"
        return f"(uint32_t)({UNSIGNED[bits]})({text})"

    def operator(self, node):
        name, args, bits = node.name, node.args, node.bits
        if name in ("add", "sub", "mul", "and", "or", "xor"):
            symbol = {"add": "+", "sub": "-", "mul": "*", "and": "&", "or": "|", "xor": "^"}[name]
            if bits == 64:
                return f"(uint64_t)((uint64_t){self.expr(args[0])} {symbol} (uint64_t){self.expr(args[1])})"
            if name in ("and", "or", "xor") and bits >= max(a.bits for a in args):
                # les bits au-dessus de la largeur sont déjà nuls des deux côtés
                return f"({self.wide(args[0])} {symbol} {self.expr(args[1])})"
            return self.cut(f"{self.wide(args[0])} {symbol} {self.expr(args[1])}", bits)
        if name == "not":
            return self.cut(f"~{self.wide(args[0])}", bits)
        if name == "neg":
            return self.cut(f"0u - {self.wide(args[0])}", bits)
        if name in ("shl", "shr", "sar"):
            if bits == 64:
                return f"v30_{name}64({self.expr(args[0])}, {self.expr(args[1])})"
            if name == "sar":
                return self.cut(f"v30_sar32({self.signed(args[0], bits)}, {self.expr(args[1])})", bits)
            return self.cut(f"v30_{name}32({self.expr(args[0])}, {self.expr(args[1])})", bits)
        if name in ("eq", "ne"):
            symbol = "==" if name == "eq" else "!="
            return f"(uint32_t)({self.expr(args[0])} {symbol} {self.expr(args[1])})"
        if name in ("lt", "le"):
            width = args[0].bits
            symbol = "<" if name == "lt" else "<="
            return f"(uint32_t)({self.signed(args[0], width)} {symbol} {self.signed(args[1], width)})"
        if name in ("ult", "ule"):
            symbol = "<" if name == "ult" else "<="
            return f"(uint32_t)({self.expr(args[0])} {symbol} {self.expr(args[1])})"
        if name == "zext":
            return self.expr(args[0]) if bits <= 32 else f"(uint64_t){self.expr(args[0])}"
        if name == "trunc":
            return self.cut(self.expr(args[0]), bits)
        if name == "sext":
            source = args[1].value
            if bits == 64:
                return f"(uint64_t)(int64_t){self.signed(args[0], source)}"
            return self.cut(f"(uint32_t)(int32_t){self.signed(args[0], source)}", bits)
        if name == "select":
            return f"(({self.expr(args[0])}) ? {self.expr(args[1])} : {self.expr(args[2])})"
        if name == "parity":
            return f"v30_parite({self.expr(args[0])})"
        if name in ("carry_add", "overflow_add", "carry_sub", "overflow_sub"):
            width = args[0].bits
            if width not in (8, 16, 32):
                raise Unsupported(f"{name} sur {width} bits")
            return f"v30_{name}{width}({self.expr(args[0])}, {self.expr(args[1])}, {self.expr(args[2])})"
        if name.startswith("helper:"):
            helper = name[7:]
            if helper not in HELPERS:
                raise Unsupported(f"helper:{helper}")
            if len(args) != HELPERS[helper]:
                raise Unsupported(f"helper:{helper} : {len(args)} arguments")
            return f"v30_h_{helper}({', '.join(self.expr(arg) for arg in args)})"
        raise Unsupported(f"opérateur inconnu : {name}")

    # ---- instructions (sans les effets) ----

    def statement(self, node):
        if isinstance(node, ir.SetTemp):
            return f"const {CARRIER[node.temp.bits]} {self.expr(node.temp)} = {self.expr(node.value)};"
        if isinstance(node, ir.SetReg):
            return f"{self.register(node.index)} = (uint16_t)({self.expr(node.value)});"
        if isinstance(node, ir.SetFlag):
            return f"v30.{node.name} = (uint8_t)({self.expr(node.value)});"
        if isinstance(node, ir.Store):
            if node.bits not in (8, 16):
                raise Unsupported(f"écriture de {node.bits} bits")
            return f"V30_ECRIRE{node.bits}({self.expr(node.address)}, ({UNSIGNED[node.bits]})({self.expr(node.value)}));"
        raise Unsupported(f"pas une instruction de l'IR : {node!r}")
