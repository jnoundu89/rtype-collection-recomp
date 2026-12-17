# license:BSD-3-Clause
# copyright-holders:ArcRecomp
"""
Nom :         chaines_c.py
Description : ce que le traducteur (v30/translate.py) et l'interpréteur de secours (v30/interprete.py) écrivent de la
              même façon : les fonctions C des chaînes répétées, et le test « l'instruction lit la mémoire »
Version :     0.1.0
Créé :        10-12-2026
Modifié :     10-12-2026
Auteur :      ArcRecomp (tiré de v30/translate.py, P5)
"""
from v60 import ir

from . import disassembler as dis
from . import emit_c
from . import lift

REP_NAMES = {0x64: "repnc", 0x65: "repc", 0xF2: "repne", 0xF3: "rep"}


def has_load(node):
    if isinstance(node, ir.Load):
        return True
    if isinstance(node, ir.Op):
        return any(has_load(arg) for arg in node.args)
    return False


def reads_memory(lifter):
    for statement in lifter.statements:
        if isinstance(statement, ir.Effect):
            return True
        if any(has_load(expression) for expression in ir.statement_expressions(statement)):
            return True
    return False


def string_function(rep, opcode, nom="v30_rep", cpu="V30", table=None):
    """La fonction C d'une chaîne répétée (do_repnc, do_repc, do_repne, do_repe et un tour de l'opcode) : rend 1 si
    elle est coupée par le budget (MAME met alors m_rep_params), 0 si elle est finie. 'nom' : le début de son nom."""
    lifter = lift.Lifter(dis.FlatMemory(b""), 0, 0, "s", None, cpu, table)
    lifter.prefix_base = ir.Temp("base", 32)
    lifter.opcode = opcode
    lift.STRING_HANDLERS[opcode](lifter)
    printer = emit_c.Printer()
    body = []
    for statement in lifter.statements:
        if isinstance(statement, ir.Effect):
            if statement.name == "port_out":
                body.append(f"V30_SORTIE{statement.args[1].bits}({printer.expr(statement.args[0])}, "
                            f"{printer.expr(statement.args[1])});")
                continue
            if statement.name == "port_in_memory":
                bits = statement.args[2].value
                body.append(f"V30_ECRIRE{bits}({printer.expr(statement.args[1])}, "
                            f"(uint{bits}_t)V30_ENTREE{bits}({printer.expr(statement.args[0])}));")
                continue
            raise emit_c.Unsupported(f"chaîne {opcode:02X} : effet {statement.name}")
        body.append(printer.statement(statement))
    for clock in lifter.clocks:
        body.append(f"V30_CYCLES_G({printer.expr(clock)});")
    compares = opcode in lift.COMPARES
    condition = {0x64: "!v30.cy", 0x65: "v30.cy",
                 0xF2: "!v30.z" if compares else "1", 0xF3: "v30.z" if compares else "1"}[rep]
    lines = [
        f"/* {REP_NAMES[rep]} {opcode:02X} : do_{REP_NAMES[rep]} de MAME, un tour à la fois */",
        f"int {nom}_{rep:02X}_{opcode:02X}(uint32_t base)",
        "{",
        "\tuint32_t c_ = v30.cw;",
        "\t(void)base;",
        "\tV30_CYCLES_G(2);",
        "\tif (c_)",
        "\t\tdo",
        "\t\t{",
    ]
    lines += [f"\t\t\t{line}" for line in body]
    lines += [
        "\t\t\tc_ = (c_ - 1u) & 0xFFFFu;",
        f"\t\t}} while (c_ > 0 && ({condition}) && V30_BUDGET());",
        "\tv30.cw = (uint16_t)c_;",
        f"\treturn c_ != 0 && ({condition});",
        "}",
    ]
    return "\n".join(lines)
