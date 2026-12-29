/* unpadded text */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* Assembler version of memchr using quadword instructions.

   Jeff Johnston, Cygnus Solutions, Feb 10/1999.

   ============================================================
   Copyright (C) 1999 by Cygnus Solutions. All rights reserved.

   Permission to use, copy, modify, and distribute this
   software is freely granted, provided that this notice
   is preserved.
   ============================================================  */
#pragma oldas
#include "common.h"

/* newlib/libc/machine/r5900/memchr.S, without its __OPTIMIZE_SIZE__ branch */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl memchr\n"
    ".text\n"
    ".ent memchr\n"
    "memchr:\n"
    ".frame $sp,0,$31\n"
    ".mask 0x00000000,0\n"
    ".fmask 0x00000000,0\n"
    "sltu $2,$6,16\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L2\n"
    "andi $5,$5,0x00ff\n"
    ".set macro\n"
    ".set reorder\n"
    "andi $2,$4,0xf\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $2,$0,$L2\n"
    "move $7,$4\n"
    ".set macro\n"
    ".set reorder\n"
    /* build a quadword value consisting of the byte to search for */
    "$L6:\n"
    "dsll $3,$5,8\n"
    "dli $2,0x0101010101010101\n"
    "daddu $10,$3,$5\n"
    "dli $3,0x8080808080808080\n"
    "pcpyh $8,$10\n"
    /* load a quadword at a time and xor with a quadword made of
     * the desired byte.  This leaves a null byte in the result
     * wherever the desired byte is located.  To find if any
     * bytes are null, we perform the following algorithm on
     * the intermediate result which we will call X:
     * (((X) - 0x01010101010101010101010101010101) & 
     * ~(X) & 0x80808080808080808080808080808080)
     * The result will be non-zero if a null byte is found and
     * hence if the loaded quadword contains the desired byte. */
    "pcpyld $9,$8,$8\n"
    "move $4,$2\n"
    "pcpyld $8,$3,$3\n"
    "$L10:\n"
    "lq $2,0($7)\n"
    "pxor $2,$2,$9\n"
    "pcpyld $10,$4,$4\n"
    "pnor $3,$0,$2\n"
    "psubb $2,$2,$10\n"
    "pand $2,$2,$3\n"
    "pand $2,$2,$8\n"
    "pcpyud $3,$2,$9\n"
    "or $2,$2,$3\n"
    ".set noreorder\n"
    ".set nomacro\n"
    /* if byte found in quadword, must search a byte at a time
     * to find actual position, otherwise continue checking
     * quadwords at a time if the length remaining warrants */
    "bnel $2,$0,$L2\n"
    "move $4,$7\n"
    ".set macro\n"
    ".set reorder\n"
    "addu $6,$6,-16\n"
    "sltu $2,$6,16\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $2,$0,$L10\n"
    "addu $7,$7,16\n"
    ".set macro\n"
    ".set reorder\n"
    "move $4,$7\n"
    /* while bytes to search >= 0 and not found, search a byte at a time */
    "$L2:\n"
    "li $2,4294901760\n"
    "addu $6,$6,-1\n"
    "ori $2,$2,0xffff\n"
    "beq $6,$2,$L20\n"
    "li $3,4294901760\n"
    "ori $3,$3,0xffff\n"
    "$L21:\n"
    "lbu $2,0($4)\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "beq $2,$5,$L31\n"
    "addu $6,$6,-1\n"
    ".set macro\n"
    ".set reorder\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "bne $6,$3,$L21\n"
    "addu $4,$4,1\n"
    ".set macro\n"
    ".set reorder\n"
    "$L20:\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "move $2,$0\n"
    ".set macro\n"
    ".set reorder\n"
    "$L31:\n"
    ".set noreorder\n"
    ".set nomacro\n"
    "j $31\n"
    "move $2,$4\n"
    ".set macro\n"
    ".set reorder\n"
    ".end memchr\n");
