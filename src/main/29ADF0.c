/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* Assembler version of memcpy using quadword instructions.

   Jeff Johnston, Cygnus Solutions, Feb 10/1999.

   ============================================================
   Copyright (C) 1999 by Cygnus Solutions. All rights reserved.

   Permission to use, copy, modify, and distribute this
   software is freely granted, provided that this notice
   is preserved.
   ============================================================  */
#pragma oldas
#include "common.h"

/* newlib/libc/machine/r5900/memcpy.S, without its __OPTIMIZE_SIZE__ branch */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl memcpy\n"
    ".text\n"
    ".ent memcpy\n"
    "memcpy:\n"
    ".frame $sp,0,$31\n"
    ".mask 0x00000000,0\n"
    ".fmask 0x00000000,0\n"
    "move $8,$4\n"
    /* if bytes to move are < 32 or src or dest are not quadword aligned, jump to
     * code that moves one byte at a time */
    "sltu $2,$6,32\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L2\n"
    "move $3,$8\n"
    ".set macro\n"
    ".set reorder\n"
    "or $2,$5,$8\n"
    "andi $2,$2,0xF\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bnel $2,$0,$L20\n"
    "addu $6,$6,-1\n"
    ".set macro\n"
    ".set reorder\n"
    "move $7,$8\n"
    /* while remainder to move is >= 32 bytes, use LQ/SQ quadword instructions
     * to move data */
    "$L5:\n"
    "lq $3,0($5)\n"
    "addu $6,$6,-32\n"
    "addu $5,$5,16\n"
    "sltu $4,$6,32\n"
    "sq $3,0($7)\n"
    "addu $7,$7,16\n"
    "lq $2,0($5)\n"
    "addu $5,$5,16\n"
    "sq $2,0($7)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $4,$0,$L5\n"
    "addu $7,$7,16\n"
    ".set macro\n"
    ".set reorder\n"
    "sltu $2,$6,8\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L2\n"
    "move $3,$7\n"
    ".set macro\n"
    ".set reorder\n"
    /* while remainder to move is >= 8 bytes, use LD/SD doubleword instructions
     * to move data */
    "$L9:\n"
    "ld $3,0($5)\n"
    "addu $6,$6,-8\n"
    "addu $5,$5,8\n"
    "sltu $2,$6,8\n"
    "sd $3,0($7)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $2,$0,$L9\n"
    "addu $7,$7,8\n"
    ".set macro\n"
    ".set reorder\n"
    "move $3,$7\n"
    /* Move any remaining bytes one at a time */
    "$L2:\n"
    "addu $6,$6,-1\n"
    "$L20:\n"
    "li $2,-1\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $6,$2,$L12\n"
    "move $4,$2\n"
    ".set macro\n"
    ".set reorder\n"
    "$L13:\n"
    "lbu $2,0($5)\n"
    "addu $6,$6,-1\n"
    "addu $5,$5,1\n"
    "sb $2,0($3)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $6,$4,$L13\n"
    "addu $3,$3,1\n"
    ".set macro\n"
    ".set reorder\n"
    "$L12:\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "move $2,$8\n"
    ".set macro\n"
    ".set reorder\n"
    ".end memcpy\n");
