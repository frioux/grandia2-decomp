/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* Assembler version of strlen that uses quadword instructions.

   Jeff Johnston, Cygnus Solutions, Feb 10/1999.

   ============================================================
   Copyright (C) 1999 by Cygnus Solutions. All rights reserved.

   Permission to use, copy, modify, and distribute this
   software is freely granted, provided that this notice
   is preserved.
   ============================================================  */
#pragma oldas
#include "common.h"

/* newlib/libc/machine/r5900/strlen.S, without its __OPTIMIZE_SIZE__ branch */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl strlen\n"
    ".text\n"
    ".ent strlen\n"
    "strlen:\n"
    ".frame $sp,0,$31\n"
    ".mask 0x00000000,0\n"
    ".fmask 0x00000000,0\n"
    /* check if src is quadword aligned, doubleword aligned, or neither in which case
     * perform checking for null terminator one byte at a time. */
    "andi $2,$4,0x7\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L15\n"
    "move $7,$4\n"
    ".set macro\n"
    ".set reorder\n"
    "andi $3,$4,0xf\n"
    "dli $2,0x0101010101010101\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $3,$0,$L12\n"
    "move $5,$4\n"
    ".set macro\n"
    ".set reorder\n"
    /* src is quadword aligned.  Load a quadword at a time and check for null terminator.
     * If null terminator is found, go and find exact position by looking at each byte
     * of the last quadword.  Otherwise, continue to next quadword and keep searching. */
    "lq $3,0($5)\n"
    "pcpyld $8,$2,$2\n"
    "dli $4,0x8080808080808080\n"
    "psubb $2,$3,$8\n"
    "pnor $3,$0,$3\n"
    "pcpyld $9,$4,$4\n"
    "pand $2,$2,$3\n"
    "pand $2,$2,$9\n"
    "pcpyud $3,$2,$8\n"
    "or $6,$3,$2\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bnel $6,$0,$L15\n"
    "move $4,$5\n"
    ".set macro\n"
    ".set reorder\n"
    "addu $5,$5,16\n"
    "$L14:\n"
    "lq $2,0($5)\n"
    "pnor $3,$0,$2\n"
    "psubb $2,$2,$8\n"
    "pand $2,$2,$3\n"
    "pand $4,$2,$9\n"
    "pcpyud $3,$4,$6\n"
    "or $3,$3,$4\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beql $3,$0,$L14\n"
    "addu $5,$5,16\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "b $L15\n"
    "move $4,$5\n"
    ".set macro\n"
    ".set reorder\n"
    /* src is doubleword aligned.  Load a doubleword at a time and check for null terminator.
     * If null terminator is found, go and find exact position by looking at each byte
     * of the last doubleword.  Otherwise, continue to next doubleword and keep searching. */
    "$L12:\n"
    "ld $3,0($5)\n"
    "dli $4,0x8080808080808080\n"
    "dsubu $2,$3,$2\n"
    "nor $3,$0,$3\n"
    "and $2,$2,$3\n"
    "and $2,$2,$4\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bnel $2,$0,$L15\n"
    "move $4,$5\n"
    ".set macro\n"
    ".set reorder\n"
    "dli $6,0x0101010101010101\n"
    "addu $5,$5,8\n"
    "$L16:\n"
    "ld $2,0($5)\n"
    "nor $3,$0,$2\n"
    "dsubu $2,$2,$6\n"
    "and $2,$2,$3\n"
    "and $2,$2,$4\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beql $2,$0,$L16\n"
    "addu $5,$5,8\n"
    ".set macro\n"
    ".set reorder\n"
    "move $4,$5\n"
    /* search a byte at a time for null terminator and then calculate length by subtracting
     * original string address from null terminator address. */
    "$L9:\n"
    "$L15:\n"
    "lb $2,0($4)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bnel $2,$0,$L9\n"
    "addu $4,$4,1\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "subu $2,$4,$7\n"
    ".set macro\n"
    ".set reorder\n"
    ".end strlen\n");
