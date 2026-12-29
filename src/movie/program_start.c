/*
 * The movie program's entry: clear .bss, then jump to MovieMain with the
 * arguments the loader left.
 */
#include "common.h"

extern s32 MovieMain();

__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00108008\n"
    ".ent func_00108008\n"
    "func_00108008:\n"
    ".set noreorder\n"
    "lui $2, %hi(gCtorList)\n"
    "lui $3, %hi(D_10D228)\n"
    "addiu $2, $2, %lo(gCtorList)\n"
    "addiu $3, $3, %lo(D_10D228)\n"
    "1:\n"
    "nop\n"
    "nop\n"
    "sq $0, 0x0($2)\n"
    "sltu $1, $2, $3\n"
    "nop\n"
    "bnez $1, 1b\n"
    "addiu $2, $2, 0x10\n"
    "j MovieMain\n"
    "nop\n"
    ".set reorder\n"
    ".end func_00108008\n");
