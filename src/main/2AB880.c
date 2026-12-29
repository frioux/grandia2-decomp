/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* Assembler version of memcmp using quadword instructions.

   Jeff Johnston, Cygnus Solutions, Feb 10/1999.

   ============================================================
   Copyright (C) 1999 by Cygnus Solutions. All rights reserved.

   Permission to use, copy, modify, and distribute this
   software is freely granted, provided that this notice
   is preserved.
   ============================================================  */
#pragma oldas
#include "common.h"

/* newlib/libc/machine/r5900/memcmp.S, without its __OPTIMIZE_SIZE__ branch */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl memcmp\n"
    ".text\n"
    ".ent memcmp\n"
    "memcmp:\n"
    ".frame $sp,0,$31\n"
    ".mask 0x00000000,0\n"
    ".fmask 0x00000000,0\n"
    /* check if length to compare >= 16 and both src and dest quad aligned */
    "sltu $2,$6,16\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L2\n"
    "or $2,$4,$5\n"
    ".set macro\n"
    ".set reorder\n"
    "andi $2,$2,0xf\n"
    "bne $2,$0,$L2\n"
    /* while bytes to compare >= 16 perform quadword compares */
    "$L5:\n"
    "lq $3,0($4)\n"
    "sltu $7,$6,32\n"
    "lq $2,0($5)\n"
    "addu $4,$4,16\n"
    "pxor $8,$2,$3\n"
    "addu $2,$5,16\n"
    "pcpyud $10,$8,$7\n"
    "or $9,$10,$8\n"
    "movz $5,$2,$9\n"
    /* when quadwords are not equal, compare a byte at a time */
    ".set noreorder\n"
    ".set nomacro\n"
    "bnel $9,$0,$L2\n"
    "addu $4,$4,-16\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $7,$0,$L5\n"
    "addu $6,$6,-16\n"
    ".set macro\n"
    ".set reorder\n"
    /* compare remaining bytes one at a time */
    "$L2:\n"
    "li $2,4294901760\n"
    "addu $6,$6,-1\n"
    "ori $2,$2,0xffff\n"
    "beq $6,$2,$L9\n"
    "li $7,4294901760\n"
    "ori $7,$7,0xffff\n"
    "$L10:\n"
    "lbu $3,0($4)\n"
    "lbu $2,0($5)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $3,$2,$L11\n"
    "addu $4,$4,1\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "subu $2,$3,$2\n"
    ".set macro\n"
    ".set reorder\n"
    "$L11:\n"
    "addu $6,$6,-1\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $6,$7,$L10\n"
    "addu $5,$5,1\n"
    ".set macro\n"
    ".set reorder\n"
    "$L9:\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "move $2,$0\n"
    ".set macro\n"
    ".set reorder\n"
    ".end memcmp\n");
