/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* Assembler version of memset using quadword instructions.

   Jeff Johnston, Cygnus Solutions, Feb 10/1999.

   ============================================================
   Copyright (C) 1999 by Cygnus Solutions. All rights reserved.

   Permission to use, copy, modify, and distribute this
   software is freely granted, provided that this notice
   is preserved.
   ============================================================  */
#pragma oldas
#include "common.h"

/* newlib/libc/machine/r5900/memset.S, without its __OPTIMIZE_SIZE__ branch */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl memset\n"
    ".text\n"
    ".ent memset\n"
    "memset:\n"
    ".frame $sp,0,$31\n"
    ".mask 0x00000000,0\n"
    ".fmask 0x00000000,0\n"
    /* if not setting a double word or more, go and set one byte at a time */
    "sltu $2,$6,8\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L2\n"
    "move $3,$4\n"
    ".set macro\n"
    ".set reorder\n"
    /* if not aligned on a quadword boundary, set one byte at a time */
    "andi $2,$4,0xf\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L2\n"
    "move $7,$4\n"
    ".set macro\n"
    ".set reorder\n"
    /* otherwise, build a double word containing the bytes to set */
    "andi $9,$5,0xff\n"
    "sltu $10,$6,32\n"
    "move $8,$9\n"
    "dsll $3,$8,8\n"
    "or $8,$3,$9\n"
    "pcpyh $3,$8\n"
    ".set noreorder\n"
    ".set nomacro\n"
    /* check if setting 32 bytes or more, otherwise set 8 bytes at a time */
    "bne $10,$0,$L31\n"
    "sltu $2,$6,8\n"
    ".set macro\n"
    ".set reorder\n"
    /* take double word built from the byte to set and make a quadword */
    "pcpyld $8,$3,$3\n"
    /* loop while bytes to set >=32 and use quadword stores */
    "$L12:\n"
    "sq $8,0($7)\n"
    "addu $6,$6,-32\n"
    "addu $7,$7,16\n"
    "sltu $2,$6,32\n"
    "sq $8,0($7)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $2,$0,$L12\n"
    "addu $7,$7,16\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "b $L31\n"
    "sltu $2,$6,8\n"
    ".set macro\n"
    ".set reorder\n"
    "$L16:\n"
    "addu $6,$6,-8\n"
    "addu $7,$7,8\n"
    "sltu $2,$6,8\n"
    "$L31:\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beql $2,$0,$L16\n"
    "sd $3,0($7)\n"
    ".set macro\n"
    ".set reorder\n"
    "move $3,$7\n"
    /* loop while bytes left to set and set one byte at a time */
    "$L2:\n"
    "li $2,4294901760\n"
    "addu $6,$6,-1\n"
    "ori $2,$2,0xffff\n"
    "beq $6,$2,$L19\n"
    "li $2,4294901760\n"
    "ori $2,$2,0xffff\n"
    "$L20:\n"
    "sb $5,0($3)\n"
    "addu $6,$6,-1\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $6,$2,$L20\n"
    "addu $3,$3,1\n"
    ".set macro\n"
    ".set reorder\n"
    "$L19:\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "move $2,$4\n"
    ".set macro\n"
    ".set reorder\n"
    ".end memset\n");
