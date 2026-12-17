# license:BSD-3-Clause
# copyright-holders:Aaron Giles, Olivier Galibert
"""
Nom :         disassembler.py
Description : décodeur du NEC V30 (mode natif), avec opérandes structurés, flot de contrôle et cibles
Version :     0.1.0
Créé :        08-12-2026
Modifié :     08-12-2026
Auteur :      ArcRecomp (portage en Python)

Portage de src/devices/cpu/nec/necdasm.cpp et necdasm.h de MAME 0.289 (BSD-3-Clause ; necdasm.cpp :
copyright Aaron Giles, écrit pour l'i386 par Ville Linde et converti au NEC-V par Aaron Giles ; necdasm.h :
copyright Olivier Galibert). La copie lue est dans irem/reference/mame/nec/.

Le texte de chaque instruction est celui de MAME au caractère près, espaces compris (le mnémonique est
complété à 8 caractères par "%-8s", même quand rien ne le suit : "nop     "), ainsi que la longueur et les
drapeaux. irem/reference/compare_v30_with_mame.py le vérifie contre oracle_v30, qui compile le source de
MAME tel quel, sur le programme de R-Type, sur une image aléatoire et sur une image de tous les opcodes. En
plus du texte, chaque instruction porte ses opérandes décodés, son flot de contrôle et sa cible : c'est ce
qu'utilisent les outils d'analyse et le lift.

Ce qui est porté : disassemble en mode natif (get_mode() = 1), les tables necv_opcode_table1 et
necv_opcode_table2, les 13 tables de groupes, nec_reg, nec_reg8, nec_sreg, nec_sfreg, FETCH et FETCH16,
hexstring, shexstring, handle_modrm, handle_param, handle_fpu et decode_opcode. Ce qui ne l'est pas :
- dis80, le mode d'émulation 8080 (get_mode() = 0, où le V30 passe après BRKEM) : R-Type ne l'utilise
  jamais, et la carte M72 ne le demande pas ;
- la table de déchiffrement (m_decryption_table), qui ne sert qu'aux V25/V35 chiffrés d'Irem : le V30 de
  R-Type n'est pas chiffré.

Particularités de MAME reproduites (elles sont dans text, length et flags) :
- MAX_LENGTH : FETCH ne lit pas plus de 8 octets ; au-delà, il rend 0xFF sans avancer. FETCH16 ne teste
  que son premier octet : commencé au 8e, il en lit deux et l'instruction fait 9 octets. Après 8 préfixes,
  l'opcode est donc un 0xFF fictif (group2w, ModRM 0xFF : "???"). Le V30 n'a pas cette limite : pour
  lui, ces longueurs sont celles de MAME, pas les siennes.
- Les sauts relatifs sur 16 bits (call et br rel16) : MAME calcule la cible dans le bloc de 64 Ko de
  l'adresse linéaire, (pc & 0xFFFF0000) | ((pc + d16) & 0xFFFF), et non dans le segment CS. Les relatifs
  sur 8 bits valent pc + d8 sur 32 bits, sans masque : une cible avant l'adresse 0 s'imprime FFFFFFxxh, et
  une cible au-delà de 0xFFFFF n'est pas ramenée sur 20 bits. Ces valeurs restent dans text et dans
  mame_target ; target, elle, est calculée dans CS (plus bas).
- D8-DF (FPO1, échappement vers un coprocesseur) s'impriment en instructions x87 (fadd, fld...). Le groupe
  vient de op1 & 7, où op1 est le PREMIER octet de l'instruction : derrière un préfixe, c'est le préfixe
  qui le choisit (26 D8 06 ... s'imprime "fiadd   word ptr ...", le groupe DE, car 0x26 & 7 = 6).
- Un préfixe de segment ne s'imprime que dans un opérande mémoire (ModRM, ou [adresse] de A0-A3) ; devant
  une instruction de chaîne, ou sans opérande mémoire, il disparaît du texte. Les autres préfixes (rep,
  repne, repc, repnc, buslock) s'impriment comme un mot de 8 caractères devant l'instruction.
- Les opcodes à ModRM lisent les octets de déplacement même quand l'opérande imprimé est un registre (ins,
  ext, brkcs, tsksw et movspb avec un ModRM de mémoire impriment le registre rm).
- Les entrées des V25/V35 et des V33/V53 sont imprimées comme pour ces processeurs (brkn, brks, movspa,
  brkcs, retrbi, fint, tsksw, movspb, btclr, stop, brkxa, retxa).

Interface
- decode(mem, address, cs=None) : l'instruction à l'adresse linéaire address. Ne lève jamais d'exception :
  un opcode inconnu revient en FLOW_INVALID. Les octets se lisent par mem.r8 et mem.r16 (petit-
  boutiste) aux adresses address, address + 1..., non masquées : c'est la mémoire qui les ramène sur 20
  bits (FlatMemory le fait, comme le data_buffer d'oracle_v30).
- disassemble(mem, pc) : comme nec_disassembler::disassemble, rend (texte, longueur | drapeaux).
- FlatMemory(data) : l'espace linéaire du V30 depuis l'adresse 0 ; adresses masquées sur 20 bits, 0xFF
  au-delà de la fin des données.

Instruction
- text : le texte de MAME. length, flags : la longueur, et les drapeaux que MAME rend avec elle (STEP_OVER,
  STEP_OUT, STEP_COND, et SUPPORTED, toujours mis), comme oracle_v30 les écrit.
- mnemonic : le nom NEC de l'instruction, sans préfixe (mov, br, bne, dbnz, add4s, test1, brkem...). Les
  entrées de MAME qui écrivent un opérande dans leur nom ("push    ds1", "mov     psw,ah", "not1    cy",
  "brk     3", "fpo2    0", "push    r"...) sont coupées : le premier mot est le mnémonique, le reste
  devient des opérandes. "call    far ptr " et "br      far ptr " (FF /3 et /5) sont call et br avec un
  opérande mémoire de 32 bits. D8-DF sont "fpo1" (le nom NEC de l'échappement), quel que soit le nom x87
  imprimé : le V30 les exécute tous de la même façon.
- prefixes : les préfixes lus, dans l'ordre, par leur nom MAME (ds1, ps, ss, ds0 pour les segments ; rep
  (F3), repne (F2), repc (65), repnc (64), buslock (F0)). segment : le dernier préfixe de segment, ou None ;
  rep : le dernier préfixe de répétition, ou None ; lock : True si buslock est lu.
- opcode : l'octet d'opcode après les préfixes, ou 0x0Fxx pour les opcodes à deux octets ; modrm : l'octet
  ModRM lu (le second octet de D8-DF compris), ou None.
- operands : la liste des Operand, dans l'ordre où MAME les imprime.
- flow, target, target_cs, mame_target, condition : plus bas.

Operand (mode, et les champs qu'il utilise ; text est l'opérande tel que MAME l'imprime)
    reg8, reg16       un registre général (reg : al..bh, aw..iy ; value : son numéro ; size : 8 ou 16)
    sreg              un registre de segment (reg : ds1, ps, ss, ds0, ou "???" pour 4-7 ; value : numéro)
    mem               un opérande mémoire (base : "bw", "bp" ou None ; index : "ix", "iy" ou None ;
                      disp : le déplacement signé, ou l'adresse sur 16 bits si ni base ni index ;
                      segment : le segment utilisé, celui du préfixe ou, sinon, ss pour une base bp et ds0
                      pour le reste ; override : True si un préfixe l'a imposé ; size : 8, 16, 32 pour un
                      pointeur lointain (C4, C5, FF /3, FF /5) ou les deux bornes de chkind, et pour FPO1 la
                      taille du nom x87 : 16, 32, 64, 80, ou 0 quand MAME n'en imprime pas)
    imm               une valeur immédiate (value : comme MAME l'imprime, donc signée pour les I8 et I16 ;
                      size : les bits qu'elle occupe dans le codage, 8 ou 16, ou 0 si elle est dans
                      l'opcode : le 1 des décalages, le 3 de "brk 3", le numéro de "fpo2")
    rel               la cible d'un relatif (value : l'adresse que MAME imprime ; disp : le déplacement
                      signé ; size : 8 ou 16)
    far               une adresse lointaine seg:off (seg : le segment ; value : l'offset)
    sfreg             un registre spécial des V25/V35 (reg : son nom ; value : son numéro)
    special           psw, cy, dir, ou r (tous les registres de "push r" et "pop r") dans reg

Flot de contrôle
- br rel8, br rel16 et br seg:off sont des sauts (FLOW_JUMP) avec cible ; br par registre ou mémoire (FF /4
  et FF /5) sont des sauts sans cible.
- call rel16 et call seg:off sont des appels (FLOW_CALL) avec cible ; FF /2 et FF /3 n'en ont pas.
- Bcc (70-7F) et les boucles E0-E3 sont des branchements (FLOW_BRANCH) avec cible. condition : pour Bcc,
  le nom NEC de la condition (v, nv, c, nc, e, ne, nh, h, n, p, pe, po, lt, ge, le, gt) ; pour les boucles,
  le nom de l'instruction (dbnzne, dbnze, dbnz, bcwz), puisqu'elles testent aussi CW.
- ret, retf et reti sont des retours (FLOW_RETURN).
- FLOW_INVALID : ce que MAME imprime "???" (opcode inconnu, entrée de groupe inconnue, registre de segment
  4-7 de 8C et 8E), et les instructions que le V30 n'a pas (celles des V25/V35 et V33/V53 ci-dessus). Elles
  n'ont pas de cible.
- Tout le reste est FLOW_NORMAL, les interruptions logicielles comprises (brk, brkv, brkem), ainsi que halt
  et FPO1, même imprimé "??? (FPU)" : on revient à l'instruction suivante.

Cibles
- Relatif (rel8 et rel16) : avec cs, target = (cs << 4) + ((ip + length + disp) & 0xFFFF), masqué sur 20
  bits, avec ip = (address - (cs << 4)) & 0xFFFF, et target_cs = cs. C'est le calcul du V30, qui reste dans
  son segment. Sans cs, target et target_cs valent None. mame_target garde toujours la valeur que MAME
  imprime : pour R-Type (CS = 0x0040, code de 0x00400 à 0x10055), elle est fausse pour les rel16 qui
  franchissent 0x10000, et juste partout ailleurs.
- Lointain direct (call et br seg:off) : target = (seg << 4) + off, masqué sur 20 bits, et target_cs = seg.
- Indirect : ni target ni target_cs.
"""
from dataclasses import dataclass, field

# Comment l'exécution continue après une instruction (mêmes valeurs que m68000/disassembler.py)
FLOW_NORMAL = "normal"
FLOW_JUMP = "jump"            # inconditionnel, ne passe jamais à la suite
FLOW_BRANCH = "branch"        # passe à la suite ou va à la cible
FLOW_CALL = "call"            # va à la cible et revient à l'instruction suivante
FLOW_RETURN = "return"
FLOW_INVALID = "invalid"

# Drapeaux de util::disasm_interface (emu.h de MAME)
LENGTHMASK = 0x0000FFFF
STEP_COND = 0x10000000
STEP_OVER = 0x20000000
STEP_OUT = 0x40000000
SUPPORTED = 0x80000000

MASK20 = 0xFFFFF
MASK32 = 0xFFFFFFFF
MAX_LENGTH = 8

# Les paramètres (necdasm.h, dans le même ordre)
(PARAM_REG8, PARAM_REG16, PARAM_REG2_8, PARAM_REG2_16, PARAM_RM8, PARAM_RM16, PARAM_RMPTR8, PARAM_RMPTR16,
 PARAM_I3, PARAM_I4, PARAM_I8, PARAM_I16, PARAM_UI8, PARAM_IMM, PARAM_ADDR, PARAM_REL8, PARAM_REL16,
 PARAM_MEM_OFFS, PARAM_SREG, PARAM_SFREG, PARAM_1, PARAM_AL, PARAM_CL, PARAM_DL, PARAM_BL, PARAM_AH,
 PARAM_CH, PARAM_DH, PARAM_BH, PARAM_AW, PARAM_CW, PARAM_DW, PARAM_BW, PARAM_SP, PARAM_BP, PARAM_IX,
 PARAM_IY) = range(1, 38)

# Les sortes d'entrées (necdasm.h, dans le même ordre)
(MODRM, GROUP, FPU, TWO_BYTE, PREFIX, SEG_PS, SEG_DS0, SEG_DS1, SEG_SS) = range(1, 10)

# Une entrée : (mnemonic, flags, param1, param2, param3, dasm_flags), comme NEC_I386_OPCODE
_UNKNOWN = ("???", 0, 0, 0, 0, 0)

# Les tables de necdasm.cpp, transcrites telles quelles (necv_opcode_table1, necv_opcode_table2, puis les
# tables des groupes et nec_sfreg)
NECV_OPCODE_TABLE1 = (
    ("add",                MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 00
    ("add",                MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 01
    ("add",                MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 02
    ("add",                MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 03
    ("add",                0,        PARAM_AL,      PARAM_UI8,     0,             0),  # 04
    ("add",                0,        PARAM_AW,      PARAM_IMM,     0,             0),  # 05
    ("push    ds1",        0,        0,             0,             0,             0),  # 06
    ("pop     ds1",        0,        0,             0,             0,             0),  # 07
    ("or",                 MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 08
    ("or",                 MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 09
    ("or",                 MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 0A
    ("or",                 MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 0B
    ("or",                 0,        PARAM_AL,      PARAM_UI8,     0,             0),  # 0C
    ("or",                 0,        PARAM_AW,      PARAM_IMM,     0,             0),  # 0D
    ("push    ps",         0,        0,             0,             0,             0),  # 0E
    ("two_byte",           TWO_BYTE, 0,             0,             0,             0),  # 0F
    ("addc",               MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 10
    ("addc",               MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 11
    ("addc",               MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 12
    ("addc",               MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 13
    ("addc",               0,        PARAM_AL,      PARAM_UI8,     0,             0),  # 14
    ("addc",               0,        PARAM_AW,      PARAM_IMM,     0,             0),  # 15
    ("push    ss",         0,        0,             0,             0,             0),  # 16
    ("pop     ss",         0,        0,             0,             0,             0),  # 17
    ("subc",               MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 18
    ("subc",               MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 19
    ("subc",               MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 1A
    ("subc",               MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 1B
    ("subc",               0,        PARAM_AL,      PARAM_UI8,     0,             0),  # 1C
    ("subc",               0,        PARAM_AW,      PARAM_IMM,     0,             0),  # 1D
    ("push    ds0",        0,        0,             0,             0,             0),  # 1E
    ("pop     ds0",        0,        0,             0,             0,             0),  # 1F
    ("and",                MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 20
    ("and",                MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 21
    ("and",                MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 22
    ("and",                MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 23
    ("and",                0,        PARAM_AL,      PARAM_UI8,     0,             0),  # 24
    ("and",                0,        PARAM_AW,      PARAM_IMM,     0,             0),  # 25
    ("ds1:",               SEG_DS1,  0,             0,             0,             0),  # 26
    ("adj4a",              0,        0,             0,             0,             0),  # 27
    ("sub",                MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 28
    ("sub",                MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 29
    ("sub",                MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 2A
    ("sub",                MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 2B
    ("sub",                0,        PARAM_AL,      PARAM_UI8,     0,             0),  # 2C
    ("sub",                0,        PARAM_AW,      PARAM_IMM,     0,             0),  # 2D
    ("ps:",                SEG_PS,   0,             0,             0,             0),  # 2E
    ("adj4s",              0,        0,             0,             0,             0),  # 2F
    ("xor",                MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 30
    ("xor",                MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 31
    ("xor",                MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 32
    ("xor",                MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 33
    ("xor",                0,        PARAM_AL,      PARAM_UI8,     0,             0),  # 34
    ("xor",                0,        PARAM_AW,      PARAM_IMM,     0,             0),  # 35
    ("ss:",                SEG_SS,   0,             0,             0,             0),  # 36
    ("adjba",              0,        0,             0,             0,             0),  # 37
    ("cmp",                MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 38
    ("cmp",                MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 39
    ("cmp",                MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 3A
    ("cmp",                MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 3B
    ("cmp",                0,        PARAM_AL,      PARAM_UI8,     0,             0),  # 3C
    ("cmp",                0,        PARAM_AW,      PARAM_IMM,     0,             0),  # 3D
    ("ds0:",               SEG_DS0,  0,             0,             0,             0),  # 3E
    ("adjbs",              0,        0,             0,             0,             0),  # 3F
    ("inc",                0,        PARAM_AW,      0,             0,             0),  # 40
    ("inc",                0,        PARAM_CW,      0,             0,             0),  # 41
    ("inc",                0,        PARAM_DW,      0,             0,             0),  # 42
    ("inc",                0,        PARAM_BW,      0,             0,             0),  # 43
    ("inc",                0,        PARAM_SP,      0,             0,             0),  # 44
    ("inc",                0,        PARAM_BP,      0,             0,             0),  # 45
    ("inc",                0,        PARAM_IX,      0,             0,             0),  # 46
    ("inc",                0,        PARAM_IY,      0,             0,             0),  # 47
    ("dec",                0,        PARAM_AW,      0,             0,             0),  # 48
    ("dec",                0,        PARAM_CW,      0,             0,             0),  # 49
    ("dec",                0,        PARAM_DW,      0,             0,             0),  # 4A
    ("dec",                0,        PARAM_BW,      0,             0,             0),  # 4B
    ("dec",                0,        PARAM_SP,      0,             0,             0),  # 4C
    ("dec",                0,        PARAM_BP,      0,             0,             0),  # 4D
    ("dec",                0,        PARAM_IX,      0,             0,             0),  # 4E
    ("dec",                0,        PARAM_IY,      0,             0,             0),  # 4F
    ("push",               0,        PARAM_AW,      0,             0,             0),  # 50
    ("push",               0,        PARAM_CW,      0,             0,             0),  # 51
    ("push",               0,        PARAM_DW,      0,             0,             0),  # 52
    ("push",               0,        PARAM_BW,      0,             0,             0),  # 53
    ("push",               0,        PARAM_SP,      0,             0,             0),  # 54
    ("push",               0,        PARAM_BP,      0,             0,             0),  # 55
    ("push",               0,        PARAM_IX,      0,             0,             0),  # 56
    ("push",               0,        PARAM_IY,      0,             0,             0),  # 57
    ("pop",                0,        PARAM_AW,      0,             0,             0),  # 58
    ("pop",                0,        PARAM_CW,      0,             0,             0),  # 59
    ("pop",                0,        PARAM_DW,      0,             0,             0),  # 5A
    ("pop",                0,        PARAM_BW,      0,             0,             0),  # 5B
    ("pop",                0,        PARAM_SP,      0,             0,             0),  # 5C
    ("pop",                0,        PARAM_BP,      0,             0,             0),  # 5D
    ("pop",                0,        PARAM_IX,      0,             0,             0),  # 5E
    ("pop",                0,        PARAM_IY,      0,             0,             0),  # 5F
    ("push    r",          0,        0,             0,             0,             0),  # 60
    ("pop     r",          0,        0,             0,             0,             0),  # 61
    ("chkind",             MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 62
    ("brkn",               0,        PARAM_UI8,     0,             0,             STEP_OVER),  # 63
    ("repnc",              PREFIX,   0,             0,             0,             0),  # 64
    ("repc",               PREFIX,   0,             0,             0,             0),  # 65
    ("fpo2    0",          0,        0,             0,             0,             0),  # 66
    ("fpo2    1",          0,        0,             0,             0,             0),  # 67
    ("push",               0,        PARAM_IMM,     0,             0,             0),  # 68
    ("mul",                MODRM,    PARAM_REG16,   PARAM_RM16,    PARAM_IMM,     0),  # 69
    ("push",               0,        PARAM_I8,      0,             0,             0),  # 6A
    ("mul",                MODRM,    PARAM_REG16,   PARAM_RM16,    PARAM_I8,      0),  # 6B
    ("inmb",               0,        0,             0,             0,             0),  # 6C
    ("inmw",               0,        0,             0,             0,             0),  # 6D
    ("outmb",              0,        0,             0,             0,             0),  # 6E
    ("outmw",              0,        0,             0,             0,             0),  # 6F
    ("bv",                 0,        PARAM_REL8,    0,             0,             STEP_COND),  # 70
    ("bnv",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 71
    ("bc",                 0,        PARAM_REL8,    0,             0,             STEP_COND),  # 72
    ("bnc",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 73
    ("be",                 0,        PARAM_REL8,    0,             0,             STEP_COND),  # 74
    ("bne",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 75
    ("bnh",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 76
    ("bh",                 0,        PARAM_REL8,    0,             0,             STEP_COND),  # 77
    ("bn",                 0,        PARAM_REL8,    0,             0,             STEP_COND),  # 78
    ("bp",                 0,        PARAM_REL8,    0,             0,             STEP_COND),  # 79
    ("bpe",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 7A
    ("bpo",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 7B
    ("blt",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 7C
    ("bge",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 7D
    ("ble",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 7E
    ("bgt",                0,        PARAM_REL8,    0,             0,             STEP_COND),  # 7F
    ("immb",               GROUP,    0,             0,             0,             0),  # 80
    ("immw",               GROUP,    0,             0,             0,             0),  # 81
    ("immb",               GROUP,    0,             0,             0,             0),  # 82
    ("immws",              GROUP,    0,             0,             0,             0),  # 83
    ("test",               MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 84
    ("test",               MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 85
    ("xch",                MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 86
    ("xch",                MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 87
    ("mov",                MODRM,    PARAM_RM8,     PARAM_REG8,    0,             0),  # 88
    ("mov",                MODRM,    PARAM_RM16,    PARAM_REG16,   0,             0),  # 89
    ("mov",                MODRM,    PARAM_REG8,    PARAM_RM8,     0,             0),  # 8A
    ("mov",                MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 8B
    ("mov",                MODRM,    PARAM_RM16,    PARAM_SREG,    0,             0),  # 8C
    ("ldea",               MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # 8D
    ("mov",                MODRM,    PARAM_SREG,    PARAM_RM16,    0,             0),  # 8E
    ("pop",                MODRM,    PARAM_RM16,    0,             0,             0),  # 8F
    ("nop",                0,        0,             0,             0,             0),  # 90
    ("xch",                0,        PARAM_AW,      PARAM_CW,      0,             0),  # 91
    ("xch",                0,        PARAM_AW,      PARAM_DW,      0,             0),  # 92
    ("xch",                0,        PARAM_AW,      PARAM_BW,      0,             0),  # 93
    ("xch",                0,        PARAM_AW,      PARAM_SP,      0,             0),  # 94
    ("xch",                0,        PARAM_AW,      PARAM_BP,      0,             0),  # 95
    ("xch",                0,        PARAM_AW,      PARAM_IX,      0,             0),  # 96
    ("xch",                0,        PARAM_AW,      PARAM_IY,      0,             0),  # 97
    ("cvtbw",              0,        0,             0,             0,             0),  # 98
    ("cvtwl",              0,        0,             0,             0,             0),  # 99
    ("call",               0,        PARAM_ADDR,    0,             0,             STEP_OVER),  # 9A
    ("poll",               0,        0,             0,             0,             0),  # 9B
    ("push    psw",        0,        0,             0,             0,             0),  # 9C
    ("pop     psw",        0,        0,             0,             0,             0),  # 9D
    ("mov     psw,ah",     0,        0,             0,             0,             0),  # 9E
    ("mov     ah,psw",     0,        0,             0,             0,             0),  # 9F
    ("mov",                0,        PARAM_AL,      PARAM_MEM_OFFS,0,             0),  # A0
    ("mov",                0,        PARAM_AW,      PARAM_MEM_OFFS,0,             0),  # A1
    ("mov",                0,        PARAM_MEM_OFFS,PARAM_AL,      0,             0),  # A2
    ("mov",                0,        PARAM_MEM_OFFS,PARAM_AW,      0,             0),  # A3
    ("movbkb",             0,        0,             0,             0,             0),  # A4
    ("movbkw",             0,        0,             0,             0,             0),  # A5
    ("cmpbkb",             0,        0,             0,             0,             0),  # A6
    ("cmpbkw",             0,        0,             0,             0,             0),  # A7
    ("test",               0,        PARAM_AL,      PARAM_UI8,     0,             0),  # A8
    ("test",               0,        PARAM_AW,      PARAM_IMM,     0,             0),  # A9
    ("stmb",               0,        0,             0,             0,             0),  # AA
    ("stmw",               0,        0,             0,             0,             0),  # AB
    ("ldmb",               0,        0,             0,             0,             0),  # AC
    ("ldmw",               0,        0,             0,             0,             0),  # AD
    ("cmpmb",              0,        0,             0,             0,             0),  # AE
    ("cmpmw",              0,        0,             0,             0,             0),  # AF
    ("mov",                0,        PARAM_AL,      PARAM_UI8,     0,             0),  # B0
    ("mov",                0,        PARAM_CL,      PARAM_UI8,     0,             0),  # B1
    ("mov",                0,        PARAM_DL,      PARAM_UI8,     0,             0),  # B2
    ("mov",                0,        PARAM_BL,      PARAM_UI8,     0,             0),  # B3
    ("mov",                0,        PARAM_AH,      PARAM_UI8,     0,             0),  # B4
    ("mov",                0,        PARAM_CH,      PARAM_UI8,     0,             0),  # B5
    ("mov",                0,        PARAM_DH,      PARAM_UI8,     0,             0),  # B6
    ("mov",                0,        PARAM_BH,      PARAM_UI8,     0,             0),  # B7
    ("mov",                0,        PARAM_AW,      PARAM_IMM,     0,             0),  # B8
    ("mov",                0,        PARAM_CW,      PARAM_IMM,     0,             0),  # B9
    ("mov",                0,        PARAM_DW,      PARAM_IMM,     0,             0),  # BA
    ("mov",                0,        PARAM_BW,      PARAM_IMM,     0,             0),  # BB
    ("mov",                0,        PARAM_SP,      PARAM_IMM,     0,             0),  # BC
    ("mov",                0,        PARAM_BP,      PARAM_IMM,     0,             0),  # BD
    ("mov",                0,        PARAM_IX,      PARAM_IMM,     0,             0),  # BE
    ("mov",                0,        PARAM_IY,      PARAM_IMM,     0,             0),  # BF
    ("shiftbi",            GROUP,    0,             0,             0,             0),  # C0
    ("shiftwi",            GROUP,    0,             0,             0,             0),  # C1
    ("ret",                0,        PARAM_I16,     0,             0,             STEP_OUT),  # C2
    ("ret",                0,        0,             0,             0,             STEP_OUT),  # C3
    ("mov     ds1,",       MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # C4
    ("mov     ds0,",       MODRM,    PARAM_REG16,   PARAM_RM16,    0,             0),  # C5
    ("mov",                MODRM,    PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # C6
    ("mov",                MODRM,    PARAM_RMPTR16, PARAM_IMM,     0,             0),  # C7
    ("prepare",            0,        PARAM_I16,     PARAM_UI8,     0,             0),  # C8
    ("dispose",            0,        0,             0,             0,             0),  # C9
    ("retf",               0,        PARAM_I16,     0,             0,             STEP_OUT),  # CA
    ("retf",               0,        0,             0,             0,             STEP_OUT),  # CB
    ("brk     3",          0,        0,             0,             0,             STEP_OVER),  # CC
    ("brk",                0,        PARAM_UI8,     0,             0,             STEP_OVER),  # CD
    ("brkv",               0,        0,             0,             0,             STEP_OVER | STEP_COND),  # CE
    ("reti",               0,        0,             0,             0,             STEP_OUT),  # CF
    ("shiftb",             GROUP,    0,             0,             0,             0),  # D0
    ("shiftw",             GROUP,    0,             0,             0,             0),  # D1
    ("shiftbv",            GROUP,    0,             0,             0,             0),  # D2
    ("shiftwv",            GROUP,    0,             0,             0,             0),  # D3
    ("cvtbd",              0,        PARAM_I8,      0,             0,             0),  # D4
    ("cvtdb",              0,        PARAM_I8,      0,             0,             0),  # D5
    ("???",                0,        0,             0,             0,             0),  # D6
    ("trans",              0,        0,             0,             0,             0),  # D7
    ("escape",             FPU,      0,             0,             0,             0),  # D8
    ("escape",             FPU,      0,             0,             0,             0),  # D9
    ("escape",             FPU,      0,             0,             0,             0),  # DA
    ("escape",             FPU,      0,             0,             0,             0),  # DB
    ("escape",             FPU,      0,             0,             0,             0),  # DC
    ("escape",             FPU,      0,             0,             0,             0),  # DD
    ("escape",             FPU,      0,             0,             0,             0),  # DE
    ("escape",             FPU,      0,             0,             0,             0),  # DF
    ("dbnzne",             0,        PARAM_REL8,    0,             0,             STEP_COND),  # E0
    ("dbnze",              0,        PARAM_REL8,    0,             0,             STEP_COND),  # E1
    ("dbnz",               0,        PARAM_REL8,    0,             0,             STEP_COND),  # E2
    ("bcwz",               0,        PARAM_REL8,    0,             0,             STEP_COND),  # E3
    ("in",                 0,        PARAM_AL,      PARAM_UI8,     0,             0),  # E4
    ("in",                 0,        PARAM_AW,      PARAM_UI8,     0,             0),  # E5
    ("out",                0,        PARAM_UI8,     PARAM_AL,      0,             0),  # E6
    ("out",                0,        PARAM_UI8,     PARAM_AW,      0,             0),  # E7
    ("call",               0,        PARAM_REL16,   0,             0,             STEP_OVER),  # E8
    ("br",                 0,        PARAM_REL16,   0,             0,             0),  # E9
    ("br",                 0,        PARAM_ADDR,    0,             0,             0),  # EA
    ("br",                 0,        PARAM_REL8,    0,             0,             0),  # EB
    ("in",                 0,        PARAM_AL,      PARAM_DW,      0,             0),  # EC
    ("in",                 0,        PARAM_AW,      PARAM_DW,      0,             0),  # ED
    ("out",                0,        PARAM_DW,      PARAM_AL,      0,             0),  # EE
    ("out",                0,        PARAM_DW,      PARAM_AW,      0,             0),  # EF
    ("buslock",            PREFIX,   0,             0,             0,             0),  # F0
    ("brks",               0,        PARAM_UI8,     0,             0,             STEP_OVER),  # F1
    ("repne",              PREFIX,   0,             0,             0,             0),  # F2
    ("rep",                PREFIX,   0,             0,             0,             0),  # F3
    ("halt",               0,        0,             0,             0,             0),  # F4
    ("not1    cy",         0,        0,             0,             0,             0),  # F5
    ("group1b",            GROUP,    0,             0,             0,             0),  # F6
    ("group1w",            GROUP,    0,             0,             0,             0),  # F7
    ("clr1    cy",         0,        0,             0,             0,             0),  # F8
    ("set1    cy",         0,        0,             0,             0,             0),  # F9
    ("di",                 0,        0,             0,             0,             0),  # FA
    ("ei",                 0,        0,             0,             0,             0),  # FB
    ("clr1    dir",        0,        0,             0,             0,             0),  # FC
    ("set1    dir",        0,        0,             0,             0,             0),  # FD
    ("group2b",            GROUP,    0,             0,             0,             0),  # FE
    ("group2w",            GROUP,    0,             0,             0,             0),  # FF
)

NECV_OPCODE_TABLE2 = [_UNKNOWN] * 256
NECV_OPCODE_TABLE2[0x10] = ("test1",              MODRM,    PARAM_RMPTR8,  PARAM_CL,      0,             0)
NECV_OPCODE_TABLE2[0x11] = ("test1",              MODRM,    PARAM_RMPTR16, PARAM_CL,      0,             0)
NECV_OPCODE_TABLE2[0x12] = ("clr1",               MODRM,    PARAM_RMPTR8,  PARAM_CL,      0,             0)
NECV_OPCODE_TABLE2[0x13] = ("clr1",               MODRM,    PARAM_RMPTR16, PARAM_CL,      0,             0)
NECV_OPCODE_TABLE2[0x14] = ("set1",               MODRM,    PARAM_RMPTR8,  PARAM_CL,      0,             0)
NECV_OPCODE_TABLE2[0x15] = ("set1",               MODRM,    PARAM_RMPTR16, PARAM_CL,      0,             0)
NECV_OPCODE_TABLE2[0x16] = ("not1",               MODRM,    PARAM_RMPTR8,  PARAM_CL,      0,             0)
NECV_OPCODE_TABLE2[0x17] = ("not1",               MODRM,    PARAM_RMPTR16, PARAM_CL,      0,             0)
NECV_OPCODE_TABLE2[0x18] = ("test1",              MODRM,    PARAM_RMPTR8,  PARAM_I3,      0,             0)
NECV_OPCODE_TABLE2[0x19] = ("test1",              MODRM,    PARAM_RMPTR16, PARAM_I4,      0,             0)
NECV_OPCODE_TABLE2[0x1A] = ("clr1",               MODRM,    PARAM_RMPTR8,  PARAM_I3,      0,             0)
NECV_OPCODE_TABLE2[0x1B] = ("clr1",               MODRM,    PARAM_RMPTR16, PARAM_I4,      0,             0)
NECV_OPCODE_TABLE2[0x1C] = ("set1",               MODRM,    PARAM_RMPTR8,  PARAM_I3,      0,             0)
NECV_OPCODE_TABLE2[0x1D] = ("set1",               MODRM,    PARAM_RMPTR16, PARAM_I4,      0,             0)
NECV_OPCODE_TABLE2[0x1E] = ("not1",               MODRM,    PARAM_RMPTR8,  PARAM_I3,      0,             0)
NECV_OPCODE_TABLE2[0x1F] = ("not1",               MODRM,    PARAM_RMPTR16, PARAM_I4,      0,             0)
NECV_OPCODE_TABLE2[0x20] = ("add4s",              0,        0,             0,             0,             0)
NECV_OPCODE_TABLE2[0x22] = ("sub4s",              0,        0,             0,             0,             0)
NECV_OPCODE_TABLE2[0x25] = ("movspa",             0,        0,             0,             0,             0)
NECV_OPCODE_TABLE2[0x26] = ("cmp4s",              0,        0,             0,             0,             0)
NECV_OPCODE_TABLE2[0x28] = ("rol4",               MODRM,    PARAM_RMPTR8,  0,             0,             0)
NECV_OPCODE_TABLE2[0x2A] = ("ror4",               MODRM,    PARAM_RMPTR8,  0,             0,             0)
NECV_OPCODE_TABLE2[0x2D] = ("brkcs",              MODRM,    PARAM_REG2_16, 0,             0,             STEP_OVER)
NECV_OPCODE_TABLE2[0x31] = ("ins",                MODRM,    PARAM_REG2_8,  PARAM_REG8,    0,             0)
NECV_OPCODE_TABLE2[0x33] = ("ext",                MODRM,    PARAM_REG2_8,  PARAM_REG8,    0,             0)
NECV_OPCODE_TABLE2[0x39] = ("ins",                MODRM,    PARAM_REG2_8,  PARAM_I4,      0,             0)
NECV_OPCODE_TABLE2[0x3B] = ("ext",                MODRM,    PARAM_REG2_8,  PARAM_I4,      0,             0)
NECV_OPCODE_TABLE2[0x91] = ("retrbi",             0,        0,             0,             0,             0)
NECV_OPCODE_TABLE2[0x92] = ("fint",               0,        0,             0,             0,             0)
NECV_OPCODE_TABLE2[0x94] = ("tsksw",              MODRM,    PARAM_REG2_16, 0,             0,             0)
NECV_OPCODE_TABLE2[0x95] = ("movspb",             MODRM,    PARAM_REG2_16, 0,             0,             0)
NECV_OPCODE_TABLE2[0x9C] = ("btclr",              0,        PARAM_SFREG,   PARAM_I3,      PARAM_REL8,    STEP_COND)
NECV_OPCODE_TABLE2[0x9E] = ("stop",               0,        0,             0,             0,             0)
NECV_OPCODE_TABLE2[0xE0] = ("brkxa",              0,        PARAM_UI8,     0,             0,             0)
NECV_OPCODE_TABLE2[0xF0] = ("retxa",              0,        PARAM_UI8,     0,             0,             0)
NECV_OPCODE_TABLE2[0xFF] = ("brkem",              0,        PARAM_UI8,     0,             0,             0)
NECV_OPCODE_TABLE2 = tuple(NECV_OPCODE_TABLE2)

IMMB_TABLE = (
    ("add",                0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 00
    ("or",                 0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 01
    ("addc",               0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 02
    ("subc",               0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 03
    ("and",                0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 04
    ("sub",                0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 05
    ("xor",                0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 06
    ("cmp",                0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 07
)

IMMW_TABLE = (
    ("add",                0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 00
    ("or",                 0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 01
    ("addc",               0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 02
    ("subc",               0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 03
    ("and",                0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 04
    ("sub",                0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 05
    ("xor",                0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 06
    ("cmp",                0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 07
)

IMMWS_TABLE = (
    ("add",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 00
    ("or",                 0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 01
    ("addc",               0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 02
    ("subc",               0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 03
    ("and",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 04
    ("sub",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 05
    ("xor",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 06
    ("cmp",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 07
)

SHIFTBI_TABLE = (
    ("rol",                0,        PARAM_RMPTR8,  PARAM_I8,      0,             0),  # 00
    ("ror",                0,        PARAM_RMPTR8,  PARAM_I8,      0,             0),  # 01
    ("rolc",               0,        PARAM_RMPTR8,  PARAM_I8,      0,             0),  # 02
    ("rorc",               0,        PARAM_RMPTR8,  PARAM_I8,      0,             0),  # 03
    ("shl",                0,        PARAM_RMPTR8,  PARAM_I8,      0,             0),  # 04
    ("shr",                0,        PARAM_RMPTR8,  PARAM_I8,      0,             0),  # 05
    ("???",                0,        PARAM_RMPTR8,  PARAM_I8,      0,             0),  # 06
    ("shra",               0,        PARAM_RMPTR8,  PARAM_I8,      0,             0),  # 07
)

SHIFTWI_TABLE = (
    ("rol",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 00
    ("ror",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 01
    ("rolc",               0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 02
    ("rorc",               0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 03
    ("shl",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 04
    ("shr",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 05
    ("???",                0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 06
    ("shra",               0,        PARAM_RMPTR16, PARAM_I8,      0,             0),  # 07
)

SHIFTB_TABLE = (
    ("rol",                0,        PARAM_RMPTR8,  PARAM_1,       0,             0),  # 00
    ("ror",                0,        PARAM_RMPTR8,  PARAM_1,       0,             0),  # 01
    ("rolc",               0,        PARAM_RMPTR8,  PARAM_1,       0,             0),  # 02
    ("rorc",               0,        PARAM_RMPTR8,  PARAM_1,       0,             0),  # 03
    ("shl",                0,        PARAM_RMPTR8,  PARAM_1,       0,             0),  # 04
    ("shr",                0,        PARAM_RMPTR8,  PARAM_1,       0,             0),  # 05
    ("???",                0,        PARAM_RMPTR8,  PARAM_1,       0,             0),  # 06
    ("shra",               0,        PARAM_RMPTR8,  PARAM_1,       0,             0),  # 07
)

SHIFTW_TABLE = (
    ("rol",                0,        PARAM_RMPTR16, PARAM_1,       0,             0),  # 00
    ("ror",                0,        PARAM_RMPTR16, PARAM_1,       0,             0),  # 01
    ("rolc",               0,        PARAM_RMPTR16, PARAM_1,       0,             0),  # 02
    ("rorc",               0,        PARAM_RMPTR16, PARAM_1,       0,             0),  # 03
    ("shl",                0,        PARAM_RMPTR16, PARAM_1,       0,             0),  # 04
    ("shr",                0,        PARAM_RMPTR16, PARAM_1,       0,             0),  # 05
    ("???",                0,        PARAM_RMPTR16, PARAM_1,       0,             0),  # 06
    ("shra",               0,        PARAM_RMPTR16, PARAM_1,       0,             0),  # 07
)

SHIFTBV_TABLE = (
    ("rol",                0,        PARAM_RMPTR8,  PARAM_CL,      0,             0),  # 00
    ("ror",                0,        PARAM_RMPTR8,  PARAM_CL,      0,             0),  # 01
    ("rolc",               0,        PARAM_RMPTR8,  PARAM_CL,      0,             0),  # 02
    ("rorc",               0,        PARAM_RMPTR8,  PARAM_CL,      0,             0),  # 03
    ("shl",                0,        PARAM_RMPTR8,  PARAM_CL,      0,             0),  # 04
    ("shr",                0,        PARAM_RMPTR8,  PARAM_CL,      0,             0),  # 05
    ("???",                0,        PARAM_RMPTR8,  PARAM_CL,      0,             0),  # 06
    ("shra",               0,        PARAM_RMPTR8,  PARAM_CL,      0,             0),  # 07
)

SHIFTWV_TABLE = (
    ("rol",                0,        PARAM_RMPTR16, PARAM_CL,      0,             0),  # 00
    ("ror",                0,        PARAM_RMPTR16, PARAM_CL,      0,             0),  # 01
    ("rolc",               0,        PARAM_RMPTR16, PARAM_CL,      0,             0),  # 02
    ("rorc",               0,        PARAM_RMPTR16, PARAM_CL,      0,             0),  # 03
    ("shl",                0,        PARAM_RMPTR16, PARAM_CL,      0,             0),  # 04
    ("shr",                0,        PARAM_RMPTR16, PARAM_CL,      0,             0),  # 05
    ("???",                0,        PARAM_RMPTR16, PARAM_CL,      0,             0),  # 06
    ("shra",               0,        PARAM_RMPTR16, PARAM_CL,      0,             0),  # 07
)

GROUP1B_TABLE = (
    ("test",               0,        PARAM_RMPTR8,  PARAM_UI8,     0,             0),  # 00
    ("???",                0,        0,             0,             0,             0),  # 01
    ("not",                0,        PARAM_RMPTR8,  0,             0,             0),  # 02
    ("neg",                0,        PARAM_RMPTR8,  0,             0,             0),  # 03
    ("mulu",               0,        PARAM_RMPTR8,  0,             0,             0),  # 04
    ("mul",                0,        PARAM_RMPTR8,  0,             0,             0),  # 05
    ("divu",               0,        PARAM_RMPTR8,  0,             0,             0),  # 06
    ("div",                0,        PARAM_RMPTR8,  0,             0,             0),  # 07
)

GROUP1W_TABLE = (
    ("test",               0,        PARAM_RMPTR16, PARAM_IMM,     0,             0),  # 00
    ("???",                0,        0,             0,             0,             0),  # 01
    ("not",                0,        PARAM_RMPTR16, 0,             0,             0),  # 02
    ("neg",                0,        PARAM_RMPTR16, 0,             0,             0),  # 03
    ("mulu",               0,        PARAM_RMPTR16, 0,             0,             0),  # 04
    ("mul",                0,        PARAM_RMPTR16, 0,             0,             0),  # 05
    ("divu",               0,        PARAM_RMPTR16, 0,             0,             0),  # 06
    ("div",                0,        PARAM_RMPTR16, 0,             0,             0),  # 07
)

GROUP2B_TABLE = (
    ("inc",                0,        PARAM_RMPTR8,  0,             0,             0),  # 00
    ("dec",                0,        PARAM_RMPTR8,  0,             0,             0),  # 01
    ("???",                0,        0,             0,             0,             0),  # 02
    ("???",                0,        0,             0,             0,             0),  # 03
    ("???",                0,        0,             0,             0,             0),  # 04
    ("???",                0,        0,             0,             0,             0),  # 05
    ("???",                0,        0,             0,             0,             0),  # 06
    ("???",                0,        0,             0,             0,             0),  # 07
)

GROUP2W_TABLE = (
    ("inc",                0,        PARAM_RMPTR16, 0,             0,             0),  # 00
    ("dec",                0,        PARAM_RMPTR16, 0,             0,             0),  # 01
    ("call",               0,        PARAM_RMPTR16, 0,             0,             STEP_OVER),  # 02
    ("call    far ptr ",   0,        PARAM_RM16,    0,             0,             STEP_OVER),  # 03
    ("br",                 0,        PARAM_RMPTR16, 0,             0,             0),  # 04
    ("br      far ptr ",   0,        PARAM_RM16,    0,             0,             0),  # 05
    ("push",               0,        PARAM_RMPTR16, 0,             0,             0),  # 06
    ("???",                0,        0,             0,             0,             0),  # 07
)

NEC_SFREG = (
    "p0", "pm0", "pmc0", "???", "???", "???", "???", "???",  # 00
    "p1", "pm1", "pmc1", "???", "???", "???", "???", "???",  # 08
    "p2", "pm2", "pmc2", "???", "???", "???", "???", "???",  # 10
    "???", "???", "???", "???", "???", "???", "???", "???",  # 18
    "???", "???", "???", "???", "???", "???", "???", "???",  # 20
    "???", "???", "???", "???", "???", "???", "???", "???",  # 28
    "???", "???", "???", "???", "???", "???", "???", "???",  # 30
    "pt", "???", "???", "pmt", "???", "???", "???", "???",  # 38
    "intm", "???", "???", "???", "ems0", "ems1", "ems2", "???",  # 40
    "???", "???", "???", "???", "exic0", "exic1", "exic2", "???",  # 48
    "???", "???", "???", "???", "???", "???", "???", "???",  # 50
    "???", "???", "???", "???", "???", "???", "???", "???",  # 58
    "rxb0", "???", "txb0", "???", "???", "srms0", "stms0", "???",  # 60
    "scm0", "scc0", "brg0", "scs0", "seic0", "sric0", "stic0", "???",  # 68
    "rxb1", "???", "txb1", "???", "???", "srms1", "stms1", "???",  # 70
    "scm1", "scc1", "brg1", "scs1", "seic1", "sric1", "stic1", "???",  # 78
    "tm0", "???", "md0", "???", "???", "???", "???", "???",  # 80
    "tm1", "???", "md1", "???", "???", "???", "???", "???",  # 88
    "tmc0", "tmc1", "???", "???", "tmms0", "tmms1", "tmms2", "???",  # 90
    "???", "???", "???", "???", "tmic0", "tmic1", "tmic2", "???",  # 98
    "dmac0", "dmam0", "dmac1", "dmam1", "???", "???", "???", "???",  # A0
    "???", "???", "???", "???", "dic0", "dic1", "???", "???",  # A8
    "???", "???", "???", "???", "???", "???", "???", "???",  # B0
    "???", "???", "???", "???", "???", "???", "???", "???",  # B8
    "sar0l", "sar0m", "sar0h", "???", "dar0l", "dar0m", "dar0h", "???",  # C0
    "tc0l", "tc0h", "???", "???", "???", "???", "???", "???",  # C8
    "sar1l", "sar1m", "sar1h", "???", "dar1l", "dar1m", "dar1h", "???",  # D0
    "tc1l", "tc1h", "???", "???", "???", "???", "???", "???",  # D8
    "stbc", "rfm", "???", "???", "???", "???", "???", "???",  # E0
    "wtc", "???", "flag", "prc", "tbic", "???", "???", "irqs",  # E8
    "???", "???", "???", "???", "???", "???", "???", "???",  # F0
    "???", "???", "???", "???", "ispr", "???", "???", "idb",  # F8
)

GROUP_OP_TABLE = {
    "immb": IMMB_TABLE,
    "immw": IMMW_TABLE,
    "immws": IMMWS_TABLE,
    "shiftbi": SHIFTBI_TABLE,
    "shiftwi": SHIFTWI_TABLE,
    "shiftb": SHIFTB_TABLE,
    "shiftw": SHIFTW_TABLE,
    "shiftbv": SHIFTBV_TABLE,
    "shiftwv": SHIFTWV_TABLE,
    "group1b": GROUP1B_TABLE,
    "group1w": GROUP1W_TABLE,
    "group2b": GROUP2B_TABLE,
    "group2w": GROUP2W_TABLE,
}

NEC_REG = ("aw", "cw", "dw", "bw", "sp", "bp", "ix", "iy")
NEC_REG8 = ("al", "cl", "dl", "bl", "ah", "ch", "dh", "bh")
NEC_SREG = ("ds1", "ps", "ss", "ds0", "???", "???", "???", "???")

# handle_fpu : les formes mémoire, par groupe (op1 & 7) puis par champ reg du ModRM : (début du texte,
# taille en bits de l'opérande), None pour "??? (FPU)". Le texte imprimé est le début suivi de m_modrm_string.
_FPU_MEMORY = (
    (("fadd    dword ptr ", 32), ("fmul    dword ptr ", 32), ("fcom    dword ptr ", 32),
     ("fcomp   dword ptr ", 32), ("fsub    dword ptr ", 32), ("fsubr   dword ptr ", 32),
     ("fdiv    dword ptr ", 32), ("fdivr   dword ptr ", 32)),                                    # D8
    (("fld     dword ptr ", 32), None, ("fst     dword ptr ", 32), ("fstp    dword ptr ", 32),
     ("fldenv  word ptr ", 16), ("fldcw   word ptr ", 16), ("fstenv  word ptr ", 16),
     ("fstcw   word ptr ", 16)),                                                                 # D9
    (("fiadd   dword ptr ", 32), ("fimul   dword ptr ", 32), ("ficom   dword ptr ", 32),
     ("ficomp  dword ptr ", 32), ("fisub   dword ptr ", 32), ("fisubr  dword ptr ", 32),
     ("fidiv   dword ptr ", 32), ("fidivr  dword ptr ", 32)),                                    # DA
    (("fild    dword ptr ", 32), None, ("fist    dword ptr ", 32), ("fistp   dword ptr ", 32), None,
     ("fld     tword ptr ", 80), None, ("fstp    tword ptr ", 80)),                              # DB
    (("fadd    qword ptr ", 64), ("fmul    qword ptr ", 64), ("fcom    qword ptr ", 64),
     ("fcomp   qword ptr ", 64), ("fsub    qword ptr ", 64), ("fsubr   qword ptr ", 64),
     ("fdiv    qword ptr ", 64), ("fdivr   qword ptr ", 64)),                                    # DC
    (("fld     qword ptr ", 64), None, ("fst     qword ptr ", 64), ("fstp    qword ptr ", 64),
     ("frstor  ", 0), None, ("fsave   ", 0), ("fstsw   word ptr ", 16)),                         # DD
    (("fiadd   word ptr ", 16), ("fimul   word ptr ", 16), ("ficom   word ptr ", 16),
     ("ficomp  word ptr ", 16), ("fisub   word ptr ", 16), ("fisubr  word ptr ", 16),
     ("fidiv   word ptr ", 16), ("fidivr  word ptr ", 16)),                                      # DE
    (("fild    word ptr ", 16), None, ("fist    word ptr ", 16), ("fistp   word ptr ", 16),
     ("fbld    ", 0), ("fild    qword ptr ", 64), ("fbstp   ", 0), ("fistp   qword ptr ", 64)),  # DF
)

_FPU_UNKNOWN = "??? (FPU)"


def _fpu_register_table(cases):
    """Les formes registre d'un groupe (op2 >= 0xC0), indexées par op2 & 0x3F : cases est une suite de
    ((premier, dernier), texte), comme les case du switch de MAME ; %d est remplacé par op2 & 7."""
    table = [_FPU_UNKNOWN] * 64
    for (first, last), text in cases:
        for number in range(first, last + 1):
            table[number] = text
    return tuple(table)


_FPU_REGISTER = (
    _fpu_register_table((                                                                        # D8
        ((0x00, 0x07), "fadd    st(0),st(%d)"), ((0x08, 0x0F), "fcom    st(0),st(%d)"),
        ((0x10, 0x17), "fsub    st(0),st(%d)"), ((0x18, 0x1F), "fdiv    st(0),st(%d)"),
        ((0x20, 0x27), "fmul    st(0),st(%d)"), ((0x28, 0x2F), "fcomp   st(0),st(%d)"),
        ((0x30, 0x37), "fsubr   st(0),st(%d)"), ((0x38, 0x3F), "fdivr   st(0),st(%d)"))),
    _fpu_register_table((                                                                        # D9
        ((0x00, 0x07), "fld     st(0),st(%d)"), ((0x08, 0x0F), "fxch    st(0),st(%d)"),
        ((0x10, 0x10), "fnop"), ((0x20, 0x20), "fchs"), ((0x21, 0x21), "fabs"), ((0x24, 0x24), "ftst"),
        ((0x25, 0x25), "fxam"), ((0x28, 0x28), "fld1"), ((0x29, 0x29), "fldl2t"), ((0x2A, 0x2A), "fldl2e"),
        ((0x2B, 0x2B), "fldpi"), ((0x2C, 0x2C), "fldlg2"), ((0x2D, 0x2D), "fldln2"), ((0x2E, 0x2E), "fldz"),
        ((0x30, 0x30), "f2xm1"), ((0x31, 0x31), "fyl2x"), ((0x32, 0x32), "fptan"), ((0x33, 0x33), "fpatan"),
        ((0x34, 0x34), "fxtract"), ((0x35, 0x35), "fprem1"), ((0x36, 0x36), "fdecstp"),
        ((0x37, 0x37), "fincstp"), ((0x38, 0x38), "fprem"), ((0x39, 0x39), "fyl2xp1"),
        ((0x3A, 0x3A), "fsqrt"), ((0x3B, 0x3B), "fsincos"), ((0x3C, 0x3C), "frndint"),
        ((0x3D, 0x3D), "fscale"), ((0x3E, 0x3E), "fsin"), ((0x3F, 0x3F), "fcos"))),
    _fpu_register_table((                                                                        # DA
        ((0x00, 0x07), "fcmovb  st(0),st(%d)"), ((0x08, 0x0F), "fcmove  st(0),st(%d)"),
        ((0x10, 0x17), "fcmovbe st(0),st(%d)"), ((0x18, 0x1F), "fcmovu  st(0),st(%d)"))),
    _fpu_register_table((                                                                        # DB
        ((0x00, 0x07), "fcmovnb st(0),st(%d)"), ((0x08, 0x0F), "fcmovne st(0),st(%d)"),
        ((0x10, 0x17), "fcmovnbe st(0),st(%d)"), ((0x18, 0x1F), "fcmovnu st(0),st(%d)"),
        ((0x22, 0x22), "fclex"), ((0x23, 0x23), "finit"),
        ((0x28, 0x2F), "fucomi  st(0),st(%d)"), ((0x30, 0x37), "fcomi   st(0),st(%d)"))),
    _fpu_register_table((                                                                        # DC
        ((0x00, 0x07), "fadd    st(%d),st(0)"), ((0x08, 0x0F), "fmul    st(%d),st(0)"),
        ((0x20, 0x27), "fsubr   st(%d),st(0)"), ((0x28, 0x2F), "fsub    st(%d),st(0)"),
        ((0x30, 0x37), "fdivr   st(%d),st(0)"), ((0x38, 0x3F), "fdiv    st(%d),st(0)"))),
    _fpu_register_table((                                                                        # DD
        ((0x00, 0x07), "ffree   st(%d)"), ((0x10, 0x17), "fst     st(%d)"), ((0x18, 0x1F), "fstp    st(%d)"),
        ((0x20, 0x27), "fucom   st(%d), st(0)"), ((0x28, 0x2F), "fucomp  st(%d)"))),
    _fpu_register_table((                                                                        # DE
        ((0x00, 0x07), "faddp   st(%d)"), ((0x08, 0x0F), "fmulp   st(%d)"), ((0x19, 0x19), "fcompp"),
        ((0x20, 0x27), "fsubrp  st(%d)"), ((0x28, 0x2F), "fsubp   st(%d)"),
        ((0x30, 0x37), "fdivrp  st(%d), st(0)"), ((0x38, 0x3F), "fdivp   st(%d)"))),
    _fpu_register_table((                                                                        # DF
        ((0x20, 0x20), "fstsw   aw"), ((0x28, 0x2F), "fucomip st(%d)"), ((0x30, 0x37), "fcomip  st(%d),st(0)"))),
)

# Les segments des préfixes : nom, et texte que handle_modrm et PARAM_MEM_OFFS mettent devant le crochet
_SEGMENT_NAME = {SEG_PS: "ps", SEG_DS0: "ds0", SEG_DS1: "ds1", SEG_SS: "ss"}
_SEGMENT_TEXT = {0: "", SEG_PS: "ps:", SEG_DS0: "ds0:", SEG_DS1: "ds1:", SEG_SS: "ss:"}
_REPEATS = frozenset(("rep", "repne", "repc", "repnc"))

# handle_modrm : la base, l'index et leur texte selon le champ rm (rm 6 sans mod : une adresse directe)
_RM_REGISTERS = (("bw", "ix"), ("bw", "iy"), ("bp", "ix"), ("bp", "iy"), (None, "ix"), (None, "iy"),
                 ("bp", None), ("bw", None))
_RM_TEXT = ("bw+ix", "bw+iy", "bp+ix", "bp+iy", "ix", "iy", "bp", "bw")

# Les registres fixes des paramètres PARAM_AL à PARAM_IY : (mode, nom, numéro, taille)
_FIXED_REGISTERS = {
    PARAM_AL: ("reg8", "al", 0, 8), PARAM_CL: ("reg8", "cl", 1, 8), PARAM_DL: ("reg8", "dl", 2, 8),
    PARAM_BL: ("reg8", "bl", 3, 8), PARAM_AH: ("reg8", "ah", 4, 8), PARAM_CH: ("reg8", "ch", 5, 8),
    PARAM_DH: ("reg8", "dh", 6, 8), PARAM_BH: ("reg8", "bh", 7, 8),
    PARAM_AW: ("reg16", "aw", 0, 16), PARAM_CW: ("reg16", "cw", 1, 16), PARAM_DW: ("reg16", "dw", 2, 16),
    PARAM_BW: ("reg16", "bw", 3, 16), PARAM_SP: ("reg16", "sp", 4, 16), PARAM_BP: ("reg16", "bp", 5, 16),
    PARAM_IX: ("reg16", "ix", 6, 16), PARAM_IY: ("reg16", "iy", 7, 16),
}

# Les entrées dont le nom porte des opérandes : (mnémonique, opérandes implicites placés devant ceux des
# paramètres). Un opérande implicite : (mode, texte, reg, value, size).
_NAMED_OPERANDS = {
    "push    ds1": ("push", (("sreg", "ds1", "ds1", 0, 16),)),
    "pop     ds1": ("pop", (("sreg", "ds1", "ds1", 0, 16),)),
    "push    ps": ("push", (("sreg", "ps", "ps", 1, 16),)),
    "push    ss": ("push", (("sreg", "ss", "ss", 2, 16),)),
    "pop     ss": ("pop", (("sreg", "ss", "ss", 2, 16),)),
    "push    ds0": ("push", (("sreg", "ds0", "ds0", 3, 16),)),
    "pop     ds0": ("pop", (("sreg", "ds0", "ds0", 3, 16),)),
    "push    r": ("push", (("special", "r", "r", 0, 0),)),
    "pop     r": ("pop", (("special", "r", "r", 0, 0),)),
    "fpo2    0": ("fpo2", (("imm", "0", "", 0, 0),)),
    "fpo2    1": ("fpo2", (("imm", "1", "", 1, 0),)),
    "push    psw": ("push", (("special", "psw", "psw", 0, 16),)),
    "pop     psw": ("pop", (("special", "psw", "psw", 0, 16),)),
    "mov     psw,ah": ("mov", (("special", "psw", "psw", 0, 8), ("reg8", "ah", "ah", 4, 8))),
    "mov     ah,psw": ("mov", (("reg8", "ah", "ah", 4, 8), ("special", "psw", "psw", 0, 8))),
    "mov     ds1,": ("mov", (("sreg", "ds1", "ds1", 0, 16),)),
    "mov     ds0,": ("mov", (("sreg", "ds0", "ds0", 3, 16),)),
    "brk     3": ("brk", (("imm", "3", "", 3, 0),)),
    "not1    cy": ("not1", (("special", "cy", "cy", 0, 1),)),
    "clr1    cy": ("clr1", (("special", "cy", "cy", 0, 1),)),
    "set1    cy": ("set1", (("special", "cy", "cy", 0, 1),)),
    "clr1    dir": ("clr1", (("special", "dir", "dir", 0, 1),)),
    "set1    dir": ("set1", (("special", "dir", "dir", 0, 1),)),
    "call    far ptr ": ("call", ()),
    "br      far ptr ": ("br", ()),
}

# Les entrées dont l'opérande mémoire est un pointeur lointain (ou deux mots, pour chkind) : 32 bits
_FAR_MEMORY = frozenset(("mov     ds1,", "mov     ds0,", "chkind", "call    far ptr ", "br      far ptr "))

# Les conditions des branchements
_CONDITIONS = {
    "bv": "v", "bnv": "nv", "bc": "c", "bnc": "nc", "be": "e", "bne": "ne", "bnh": "nh", "bh": "h",
    "bn": "n", "bp": "p", "bpe": "pe", "bpo": "po", "blt": "lt", "bge": "ge", "ble": "le", "bgt": "gt",
    "dbnzne": "dbnzne", "dbnze": "dbnze", "dbnz": "dbnz", "bcwz": "bcwz",
}

# Les instructions que MAME imprime mais que le V30 n'a pas : V25/V35 (brkn, brks, movspa, brkcs, retrbi,
# fint, tsksw, movspb, btclr, stop) et V33/V53 (brkxa, retxa), d'après les commentaires des tables
_NOT_V30 = frozenset(("brkn", "brks", "movspa", "brkcs", "retrbi", "fint", "tsksw", "movspb", "btclr", "stop",
                      "brkxa", "retxa"))

_RETURNS = frozenset(("ret", "retf", "reti"))
_V25_FLOW = {"brkn": FLOW_NORMAL, "brks": FLOW_NORMAL, "movspa": FLOW_NORMAL, "brkcs": FLOW_NORMAL,
             "fint": FLOW_NORMAL, "stop": FLOW_NORMAL, "movspb": FLOW_NORMAL, "retrbi": FLOW_RETURN,
             "tsksw": FLOW_JUMP, "btclr": FLOW_BRANCH}


@dataclass(slots=True)
class Operand:
    """Un opérande décodé ; la docstring du module donne les modes et les champs de chacun."""
    mode: str
    text: str
    reg: str = ""
    base: str | None = None
    index: str | None = None
    disp: int = 0
    segment: str = ""
    override: bool = False
    size: int = 0
    value: int = 0
    seg: int = 0


@dataclass(slots=True)
class Instruction:
    address: int
    length: int
    flags: int                      # drapeaux rendus par MAME avec la longueur (STEP_*, SUPPORTED)
    mnemonic: str
    text: str
    flow: str
    operands: list = field(default_factory=list)
    prefixes: tuple = ()
    segment: str | None = None      # préfixe de segment (le dernier)
    rep: str | None = None          # préfixe de répétition (le dernier) : rep, repne, repc, repnc
    lock: bool = False              # préfixe buslock
    opcode: int = 0                 # octet d'opcode après les préfixes, 0x0Fxx pour deux octets
    modrm: int | None = None
    target: int | None = None       # cible fixe d'un saut, d'un branchement ou d'un appel (linéaire)
    target_cs: int | None = None    # le CS à la cible
    mame_target: int | None = None  # la cible d'un relatif telle que MAME l'imprime
    condition: str | None = None


class FlatMemory:
    """Lectures petit-boutistes dans un bloc d'octets, comme le V30 voit son espace linéaire depuis
    l'adresse 0, et comme le data_buffer d'oracle_v30 les fait : adresses masquées sur 20 bits, 0xFF
    au-delà de la fin des données."""

    def __init__(self, data):
        self.data = bytes(data)
        self.size = len(self.data)

    def r8(self, address):
        address &= MASK20
        return self.data[address] if address < self.size else 0xFF

    def r16(self, address):
        address &= MASK20
        if address < MASK20 and address + 1 < self.size:
            data = self.data
            return data[address] | (data[address + 1] << 8)
        return self.r8(address) | (self.r8(address + 1) << 8)

    def r32(self, address):
        return self.r16(address) | (self.r16(address + 2) << 16)


def _s8(value):
    value &= 0xFF
    return value - 0x100 if value & 0x80 else value


def _s16(value):
    value &= 0xFFFF
    return value - 0x10000 if value & 0x8000 else value


def hexstring(value, digits):
    """string_format("%0*Xh") (ou "%Xh" sans chiffres imposés) d'un uint32_t, avec un 0 devant s'il
    commence par une lettre."""
    value &= MASK32
    buffer = f"{value:0{digits}X}h" if digits else f"{value:X}h"
    return "0" + buffer if buffer[0] > "9" else buffer


def shexstring(value, digits, always):
    """La valeur (un uint32_t, ici un entier signé ou non) avec son signe : '-' si son bit 31 est mis,
    '+' si always."""
    value &= MASK32
    if value >= 0x80000000:
        return "-" + hexstring(-value, digits)
    if always:
        return "+" + hexstring(value, digits)
    return hexstring(value, digits)


class _State:
    """Les membres de nec_disassembler pendant un désassemblage, plus ce qu'il faut pour les opérandes."""
    __slots__ = ("mem", "base", "pc", "segment", "modrm", "modrm_string", "ea", "dasm_flags", "out",
                 "operands", "prefixes", "opcode", "modrm_byte", "entry", "table")

    def __init__(self, mem, pc, table=None):
        self.table = table              # m_decryption_table (V35 chiffré d'Irem) : 256 octets, ou None
        self.mem = mem
        self.base = pc                  # pc_base : l'adresse de l'instruction
        self.pc = pc
        self.segment = 0                # m_segment
        self.modrm = 0                  # m_modrm
        self.modrm_string = ""          # m_modrm_string
        self.ea = None                  # (base, index, disp) du dernier ModRM de mémoire
        self.dasm_flags = 0             # m_dasm_flags
        self.out = []                   # le flot de texte
        self.operands = []
        self.prefixes = []
        self.opcode = 0
        self.modrm_byte = None
        self.entry = None               # l'entrée imprimée (None pour FPO1)


def _fetch(s):
    pc = s.pc
    if ((pc - s.base) & MASK32) + 1 > MAX_LENGTH:
        return 0xFF
    s.pc = (pc + 1) & MASK32
    return s.mem.r8(pc)


def _fetch16(s):
    pc = s.pc
    if ((pc - s.base) & MASK32) + 1 > MAX_LENGTH:
        return 0xFF
    s.pc = (pc + 2) & MASK32
    return s.mem.r16(pc)


def _handle_modrm(s):
    s.modrm_string = ""
    s.modrm = modrm = _fetch(s)
    s.modrm_byte = modrm
    s.ea = None
    if modrm >= 0xC0:
        return
    mod = modrm >> 6
    rm = modrm & 7
    text = _SEGMENT_TEXT[s.segment] + "["
    disp = 0
    if rm == 6 and mod == 0:
        disp = _fetch16(s) & 0xFFFF
        text += hexstring(disp, 0)
        base = index = None
    else:
        base, index = _RM_REGISTERS[rm]
        text += _RM_TEXT[rm]
    if mod == 1:
        disp = _s8(_fetch(s))
        text += shexstring(disp, 0, True)
    elif mod == 2:
        disp = _s16(_fetch16(s))
        text += shexstring(disp, 0, True)
    s.modrm_string = text + "]"
    s.ea = (base, index, disp)


def _memory_operand(s, text, size, base, index, disp):
    if s.segment:
        return Operand("mem", text, base=base, index=index, disp=disp, segment=_SEGMENT_NAME[s.segment],
                       override=True, size=size)
    return Operand("mem", text, base=base, index=index, disp=disp, segment="ss" if base == "bp" else "ds0",
                   size=size)


def _modrm_operand(s, param):
    """PARAM_RM8, PARAM_RMPTR8, PARAM_RM16 et PARAM_RMPTR16."""
    if param == PARAM_RM8 or param == PARAM_RMPTR8:
        if s.modrm >= 0xC0:
            number = s.modrm & 7
            name = NEC_REG8[number]
            return name, Operand("reg8", name, reg=name, value=number, size=8)
        text = ("byte ptr " if param == PARAM_RMPTR8 else "") + s.modrm_string
        return text, _memory_operand(s, text, 8, *s.ea)
    if s.modrm >= 0xC0:
        number = s.modrm & 7
        name = NEC_REG[number]
        return name, Operand("reg16", name, reg=name, value=number, size=16)
    text = ("word ptr " if param == PARAM_RMPTR16 else "") + s.modrm_string
    return text, _memory_operand(s, text, 16, *s.ea)


def _handle_param(s, param):
    """handle_param : écrit le paramètre et range son opérande."""
    if param <= PARAM_REG2_16:
        if param == PARAM_REG8:
            number = (s.modrm >> 3) & 7
            name = NEC_REG8[number]
            operand = Operand("reg8", name, reg=name, value=number, size=8)
        elif param == PARAM_REG16:
            number = (s.modrm >> 3) & 7
            name = NEC_REG[number]
            operand = Operand("reg16", name, reg=name, value=number, size=16)
        elif param == PARAM_REG2_8:
            number = s.modrm & 7
            name = NEC_REG8[number]
            operand = Operand("reg8", name, reg=name, value=number, size=8)
        else:
            number = s.modrm & 7
            name = NEC_REG[number]
            operand = Operand("reg16", name, reg=name, value=number, size=16)
        text = name
    elif param <= PARAM_RMPTR16:
        text, operand = _modrm_operand(s, param)
    elif param == PARAM_I3:
        value = _fetch(s) & 0x07
        text = str(value)
        operand = Operand("imm", text, value=value, size=8)
    elif param == PARAM_I4:
        value = _fetch(s) & 0x0F
        text = str(value)
        operand = Operand("imm", text, value=value, size=8)
    elif param == PARAM_I8:
        value = _s8(_fetch(s))
        text = shexstring(value, 0, False)
        operand = Operand("imm", text, value=value, size=8)
    elif param == PARAM_I16:
        value = _s16(_fetch16(s))
        text = shexstring(value, 0, False)
        operand = Operand("imm", text, value=value, size=16)
    elif param == PARAM_UI8:
        value = _fetch(s)
        text = shexstring(value, 0, False)
        operand = Operand("imm", text, value=value, size=8)
    elif param == PARAM_IMM:
        value = _fetch16(s)
        text = hexstring(value, 0)
        operand = Operand("imm", text, value=value, size=16)
    elif param == PARAM_ADDR:
        address = _fetch16(s)
        segment = _fetch16(s)
        text = hexstring(segment, 4) + ":" + hexstring(address, 0)
        operand = Operand("far", text, value=address, seg=segment, size=32)
    elif param == PARAM_REL16:
        # MAME dit garder la cible dans le segment ; en fait, dans le bloc de 64 Ko du pc linéaire
        disp = _s16(_fetch16(s))
        pc = s.pc
        value = (pc & 0xFFFF0000) | ((pc + disp) & 0x0000FFFF)
        text = hexstring(value, 0)
        operand = Operand("rel", text, value=value, disp=disp, size=16)
    elif param == PARAM_REL8:
        disp = _s8(_fetch(s))
        value = (s.pc + disp) & MASK32
        text = hexstring(value, 0)
        operand = Operand("rel", text, value=value, disp=disp, size=8)
    elif param == PARAM_MEM_OFFS:
        address = _fetch16(s)
        text = _SEGMENT_TEXT[s.segment] + "[" + hexstring(address, 0) + "]"
        # A0 et A2 lisent ou écrivent un octet, A1 et A3 un mot
        operand = _memory_operand(s, text, 16 if s.opcode & 1 else 8, None, None, address)
    elif param == PARAM_SREG:
        number = (s.modrm >> 3) & 7
        text = NEC_SREG[number]
        operand = Operand("sreg", text, reg=text, value=number, size=16)
    elif param == PARAM_SFREG:
        number = _fetch(s)
        text = NEC_SFREG[number]
        operand = Operand("sfreg", text, reg=text, value=number, size=8)
    elif param == PARAM_1:
        text = "1"
        operand = Operand("imm", text, value=1, size=0)
    else:
        mode, text, number, size = _FIXED_REGISTERS[param]
        operand = Operand(mode, text, reg=text, value=number, size=size)
    s.out.append(text)
    s.operands.append(operand)


def _handle_fpu(s, op1, op2):
    """handle_fpu : D8-DF. Le groupe vient de op1 & 7, op1 étant le premier octet de l'instruction."""
    s.modrm_byte = op2
    group = op1 & 0x7
    if op2 < 0xC0:
        s.pc = (s.pc - 1) & MASK32      # recule d'un octet, pour que handle_modrm relise op2
        _handle_modrm(s)
        form = _FPU_MEMORY[group][(op2 >> 3) & 0x7]
        if form is None:
            s.out.append(_FPU_UNKNOWN)
            s.operands.append(_memory_operand(s, s.modrm_string, 0, *s.ea))
        else:
            start, size = form
            s.out.append(start + s.modrm_string)
            s.operands.append(_memory_operand(s, start[8:] + s.modrm_string, size, *s.ea))
    else:
        s.out.append(_FPU_REGISTER[group][op2 & 0x3F].replace("%d", str(op2 & 0x7)))


def _decode_opcode(s, op, op1):
    flags = op[1]
    if flags == TWO_BYTE:
        op2 = _fetch(s)
        s.opcode = 0x0F00 | op2
        _decode_opcode(s, NECV_OPCODE_TABLE2[op2], op1)
        return
    if SEG_PS <= flags <= SEG_SS:
        s.segment = flags
        s.prefixes.append(_SEGMENT_NAME[flags])
        op2 = _fetch(s)
        if s.table:
            op2 = s.table[op2]
        s.opcode = op2
        _decode_opcode(s, NECV_OPCODE_TABLE1[op2], op1)
        return
    if flags == PREFIX:
        s.out.append(f"{op[0]:<8}")
        s.prefixes.append(op[0])
        op2 = _fetch(s)
        if s.table:
            op2 = s.table[op2]
        s.opcode = op2
        _decode_opcode(s, NECV_OPCODE_TABLE1[op2], op1)
        return
    if flags == GROUP:
        _handle_modrm(s)
        _decode_opcode(s, GROUP_OP_TABLE[op[0]][(s.modrm >> 3) & 0x7], op1)
        return
    if flags == FPU:
        op2 = _fetch(s)
        _handle_fpu(s, op1, op2)
        return
    if flags == MODRM:
        _handle_modrm(s)

    s.out.append(f"{op[0]:<8}")
    s.dasm_flags = op[5]
    s.entry = op
    if op[2]:
        _handle_param(s, op[2])
    if op[3]:
        s.out.append(",")
        _handle_param(s, op[3])
    if op[4]:
        s.out.append(",")
        _handle_param(s, op[4])


def _run(mem, pc, table=None):
    """disassemble : l'état après le décodage de l'instruction à pc (mode natif). table : la table de déchiffrement
    d'un V35 d'Irem : elle passe l'opcode et l'octet qui suit un préfixe (jamais le second octet d'un 0F)."""
    s = _State(mem, pc & MASK32, table)
    op = _fetch(s)
    if table:
        op = table[op]
    s.opcode = op
    _decode_opcode(s, NECV_OPCODE_TABLE1[op], op)
    return s


def disassemble(mem, pc, table=None):
    """nec_disassembler::disassemble en mode natif : (texte, (pc - eip) | m_dasm_flags | SUPPORTED)."""
    s = _run(mem, pc, table)
    return "".join(s.out), ((s.pc - s.base) & MASK32) | s.dasm_flags | SUPPORTED


def decode(mem, address, cs=None, cpu="V30", table=None):
    """L'instruction à l'adresse linéaire address. Ne lève jamais d'exception : un opcode inconnu revient
    en FLOW_INVALID. Avec cs (le segment de code), les relatifs reçoivent leur cible dans ce segment
    (la docstring du module dit comment). cpu : « V30 » (par défaut, rien ne change) ou « V33 » : le texte, la
    longueur et les drapeaux sont ceux de MAME dans les deux cas (son désassembleur ne distingue pas les deux
    puces), seul le flot change : BRKXA et RETXA (0F E0 et 0F F0 + un octet) existent sur le V33 et, comme les
    exécute le cœur de MAME (BRKXA dans nec.cpp : nec_brk sans rien empiler pour le V33, puis XA), sautent par le
    vecteur de l'interruption de l'octet : FLOW_JUMP sans cible fixe. « V35 » (L2 du V35) : avec `table`, la table de
    déchiffrement des V35 d'Irem (256 octets) ; les instructions du V25/V35 (brkn, brks, movspa, brkcs, retrbi, fint,
    tsksw, movspb, btclr, stop) sont valides : brkn, brks, brkcs, movspa, movspb, fint et stop reviennent à
    l'instruction suivante (FLOW_NORMAL), retrbi est un retour, tsksw un saut sans cible, btclr un branchement ; brkxa et
    retxa sont invalides."""
    if cpu not in ("V30", "V33", "V35"):
        raise ValueError(f"cpu inconnu : {cpu!r}")
    if cpu == "V35" and not table:
        raise ValueError("cpu V35 : la table de déchiffrement est obligatoire")
    s = _run(mem, address, table if cpu == "V35" else None)
    address = s.base
    length = (s.pc - address) & MASK32
    entry = s.entry
    operands = s.operands
    if entry is None:
        mnemonic = "fpo1"
    else:
        name = entry[0]
        named = _NAMED_OPERANDS.get(name)
        if named is None:
            mnemonic = name
        else:
            mnemonic, implicit = named
            if implicit:
                operands = [Operand(mode, text, reg=reg, value=value, size=size)
                            for mode, text, reg, value, size in implicit] + operands
        if name in _FAR_MEMORY and operands[-1].mode == "mem":
            operands[-1].size = 32

    condition = None
    if cpu == "V33" and mnemonic in ("brkxa", "retxa"):
        flow = FLOW_JUMP
    elif cpu == "V35" and mnemonic in _V25_FLOW:
        flow = _V25_FLOW[mnemonic]
    elif mnemonic == "???" or mnemonic in _NOT_V30 or any(
            operand.mode == "sreg" and operand.reg == "???" for operand in operands):
        flow = FLOW_INVALID
    elif mnemonic in _CONDITIONS:
        flow = FLOW_BRANCH
        condition = _CONDITIONS[mnemonic]
    elif mnemonic == "br":
        flow = FLOW_JUMP
    elif mnemonic == "call":
        flow = FLOW_CALL
    elif mnemonic in _RETURNS:
        flow = FLOW_RETURN
    else:
        flow = FLOW_NORMAL

    target = target_cs = mame_target = None
    if operands:
        last = operands[-1]
        if last.mode == "rel":
            mame_target = last.value
            if cs is not None and flow != FLOW_INVALID:
                cs &= 0xFFFF
                ip = (address - (cs << 4)) & 0xFFFF
                target = ((cs << 4) + ((ip + length + last.disp) & 0xFFFF)) & MASK20
                target_cs = cs
        elif last.mode == "far" and flow != FLOW_INVALID:
            target = ((last.seg << 4) + last.value) & MASK20
            target_cs = last.seg

    segment = _SEGMENT_NAME[s.segment] if s.segment else None
    rep = None
    lock = False
    for prefix in s.prefixes:
        if prefix in _REPEATS:
            rep = prefix
        elif prefix == "buslock":
            lock = True
    return Instruction(address, length, s.dasm_flags | SUPPORTED, mnemonic, "".join(s.out), flow, operands,
                       tuple(s.prefixes), segment, rep, lock, s.opcode, s.modrm_byte, target, target_cs,
                       mame_target, condition)
