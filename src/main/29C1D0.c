/* unpadded text */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* Assembler version of strcat that uses quadword instructions.

   Jeff Johnston, Cygnus Solutions, Feb 10/1999.

   ============================================================
   Copyright (C) 1999 by Cygnus Solutions. All rights reserved.

   Permission to use, copy, modify, and distribute this
   software is freely granted, provided that this notice
   is preserved.
   ============================================================  */
#pragma oldas
#include "common.h"

/* newlib/libc/machine/r5900/strcat.S, without its __OPTIMIZE_SIZE__ branch and
 * with what the game's library has different: the doubleword loop keeps its
 * masks in $7 and $8 (the published one overwrites $4, the mask, in the delay
 * slot before it), and pcpyud reads the same register twice. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl strcat\n"
    ".text\n"
    ".ent strcat\n"
    "strcat:\n"
    ".frame $sp,32,$31\n"
    ".mask 0x80010000,-16\n"
    ".fmask 0x00000000,0\n"
    "subu $sp,$sp,32\n"
    "sq $16,0($sp)\n"
    "move $16,$4\n"
    /* check if dest string is doubleword aligned, quadword aligned or neither in which
     * case check for null terminator a byte at a time */
    "andi $2,$16,0x7\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L15\n"
    "sq $31,16($sp)\n"
    ".set macro\n"
    ".set reorder\n"
    "andi $2,$16,0xf\n"
    "dli $3,0x0101010101010101\n"
    "dli $4,0x8080808080808080\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L3\n"
    "ld $6,0($16)\n"
    ".set macro\n"
    ".set reorder\n"
    /* dest string is quadword aligned, load a quadword at a time looking for a null terminator.
     * Loop until null terminator is found and then search last quadword for actual position
     * of null terminator. */
    "lq $2,0($16)\n"
    "pcpyld $7,$3,$3\n"
    "pcpyld $8,$4,$4\n"
    "psubb $3,$2,$7\n"
    "pnor $2,$0,$2\n"
    "pand $3,$3,$2\n"
    "pand $3,$3,$8\n"
    "pcpyud $2,$3,$3\n"
    "or $3,$2,$3\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $3,$0,$L9\n"
    "move $4,$16\n"
    ".set macro\n"
    ".set reorder\n"
    "addu $6,$4,16\n"
    "$L14:\n"
    "lq $2,0($6)\n"
    "pnor $3,$0,$2\n"
    "psubb $2,$2,$7\n"
    "pand $2,$2,$3\n"
    "pand $2,$2,$8\n"
    "pcpyud $3,$2,$2\n"
    "or $2,$2,$3\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beql $2,$0,$L14\n"
    "addu $6,$6,16\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "b $L9\n"
    "move $4,$6\n"
    ".set macro\n"
    ".set reorder\n"
    /* dest is doubleword aligned.  Load a doubleword at a time, looking for a null terminator.
     * Loop until null terminator is found and then check last doubleword for actual position
     * of null terminator. */
    "$L3:\n"
    "move $7,$3\n"
    "move $8,$4\n"
    "dsubu $3,$6,$3\n"
    "nor $2,$0,$6\n"
    "and $3,$3,$2\n"
    "and $3,$3,$4\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $3,$0,$L9\n"
    "move $4,$16\n"
    ".set macro\n"
    ".set reorder\n"
    "addu $6,$16,8\n"
    "$L16:\n"
    "ld $2,0($6)\n"
    "nor $3,$0,$2\n"
    "dsubu $2,$2,$7\n"
    "and $2,$2,$3\n"
    "and $2,$2,$8\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beql $2,$0,$L16\n"
    "addu $6,$6,8\n"
    ".set macro\n"
    ".set reorder\n"
    "$L4:\n"
    "move $4,$6\n"
    /* search a byte at a time for null terminator of dest string and then copy src string
     * to this position using strcpy to complete concatenation. */
    "$L9:\n"
    "$L15:\n"
    "lb $2,0($4)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bnel $2,$0,$L9\n"
    "addu $4,$4,1\n"
    ".set macro\n"
    ".set reorder\n"
    "jal strcpy\n"
    "move $2,$16\n"
    "lq $31,16($sp)\n"
    "lq $16,0($sp)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "addu $sp,$sp,32\n"
    ".set macro\n"
    ".set reorder\n"
    ".end strcat\n");
