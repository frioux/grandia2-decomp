/* unpadded text */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* Assembler version of strcpy using quadword instructions.

   Jeff Johnston, Cygnus Solutions, Feb 10/1999.

   ============================================================
   Copyright (C) 1999 by Cygnus Solutions. All rights reserved.

   Permission to use, copy, modify, and distribute this
   software is freely granted, provided that this notice
   is preserved.
   ============================================================  */
#pragma oldas
#include "common.h"

/* newlib/libc/machine/r5900/strcpy.S, without its __OPTIMIZE_SIZE__ branch */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl strcpy\n"
    ".text\n"
    ".ent strcpy\n"
    "strcpy:\n"
    ".frame $sp,0,$31\n"
    ".mask 0x00000000,0\n"
    ".fmask 0x00000000,0\n"
    "move $7,$4\n"
    /* check if dest and src are quadword aligned, doubleword aligned,
     * or neither in which case copy a byte at a time. */
    "or $8,$5,$7\n"
    "andi $2,$8,0x7\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L7\n"
    "move $3,$7\n"
    ".set macro\n"
    ".set reorder\n"
    "andi $2,$8,0xf\n"
    "dli $9,0x0101010101010101\n"
    "dli $4,0x8080808080808080\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bnel $2,$0,$L3\n"
    "ld $10,0($5)\n"
    ".set macro\n"
    ".set reorder\n"
    /* data is quadword aligned.  Load a quadword at a time, 
     * looking for a null terminator.  If no null terminator
     * is found, copy the quadword to dest and check next
     * quadword for a null terminator. */
    "pcpyld $10,$9,$9\n"
    "lq $9,0($5)\n"
    "pcpyld $8,$4,$4\n"
    "psubb $2,$9,$10\n"
    "pnor $3,$0,$9\n"
    "pand $2,$2,$3\n"
    "pand $2,$2,$8\n"
    "pcpyud $4,$2,$9\n"
    "or $3,$2,$4\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $3,$0,$L4\n"
    "move $6,$7\n"
    ".set macro\n"
    ".set reorder\n"
    "$L2:\n"
    "sq $9,0($6)\n"
    "addu $5,$5,16\n"
    "lq $9,0($5)\n"
    "psubb $2,$9,$10\n"
    "pnor $3,$0,$9\n"
    "pand $2,$2,$3\n"
    "pand $2,$2,$8\n"
    "pcpyud $4,$2,$9\n"
    "or $3,$2,$4\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $3,$0,$L2\n"
    "addu $6,$6,16\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "b $L7\n"
    "move $3,$6\n"
    ".set macro\n"
    ".set reorder\n"
    /* data is not quadword aligned, but doubleword aligned.
     * Load a doubleword at a time, checking for a null terminator.
     * If no terminator found, copy the doubleword to dest and
     * loop and check the next doubleword. */
    "$L3:\n"
    "dsubu $2,$10,$9\n"
    "nor $3,$0,$10\n"
    "and $2,$2,$3\n"
    "and $2,$2,$4\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L4\n"
    "move $6,$7\n"
    ".set macro\n"
    ".set reorder\n"
    "$L5:\n"
    "sd $10,0($6)\n"
    "addu $5,$5,8\n"
    "ld $10,0($5)\n"
    "nor $2,$0,$10\n"
    "dsubu $3,$10,$9\n"
    "and $3,$3,$2\n"
    "and $3,$3,$4\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $3,$0,$L5\n"
    "addu $6,$6,8\n"
    ".set macro\n"
    ".set reorder\n"
    "$L4:\n"
    "move $3,$6\n"
    /* null terminator found, must copy src a byte at a time */
    "$L7:\n"
    "lbu $2,0($5)\n"
    "addu $5,$5,1\n"
    "sb $2,0($3)\n"
    "sll $2,$2,24\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L7\n"
    "addu $3,$3,1\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "move $2,$7\n"
    ".set macro\n"
    ".set reorder\n"
    ".end strcpy\n");
