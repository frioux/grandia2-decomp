/*
 * The ending program's entry: clear .bss, then jump to EndingMain with the
 * arguments the loader left.
 */
#include "common.h"

extern s32 EndingMain();

__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00178008\n"
    ".ent func_00178008\n"
    "func_00178008:\n"
    ".set noreorder\n"
    "lui $2, %hi(gCtorList)\n"
    "lui $3, %hi(D_183260)\n"
    "addiu $2, $2, %lo(gCtorList)\n"
    "addiu $3, $3, %lo(D_183260)\n"
    "1:\n"
    "nop\n"
    "nop\n"
    "sq $0, 0x0($2)\n"
    "sltu $1, $2, $3\n"
    "nop\n"
    "bnez $1, 1b\n"
    "addiu $2, $2, 0x10\n"
    "j EndingMain\n"
    "nop\n"
    ".set reorder\n"
    ".end func_00178008\n");
