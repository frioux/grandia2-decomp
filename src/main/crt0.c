/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void Exit();

/* The program's entry: clear .bss, make the main thread and the heap, then
 * call main with the arguments the loader left. */
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00250008\n"
    ".ent func_00250008\n"
    "func_00250008:\n"
    ".set noreorder\n"
    "lui $2, %hi(sndFsDirBuf)\n"
    "lui $3, %hi(D_0114CBCC)\n"
    "addiu $2, $2, %lo(sndFsDirBuf)\n"
    "addiu $3, $3, %lo(D_0114CBCC)\n"
    "1:\n"
    "nop\n"
    "nop\n"
    "sq $0, 0x0($2)\n"
    "sltu $1, $2, $3\n"
    "nop\n"
    "bnez $1, 1b\n"
    "addiu $2, $2, 0x10\n"
    /* SetupThread(gp, stack, stack size, arguments, root) */
    "lui $4, %hi(threadGp)\n"
    "lui $5, 0x01FF\n"
    "lui $6, 1\n"
    "lui $7, %hi(D_00DBCE80)\n"
    "lui $8, %hi(func_002500C0)\n"
    "addiu $4, $4, %lo(threadGp)\n"
    "addiu $5, $5, 0\n"
    "addiu $6, $6, -0x1000\n"
    "addiu $7, $7, %lo(D_00DBCE80)\n"
    "addiu $8, $8, %lo(func_002500C0)\n"
    "daddu $28, $4, $0\n"
    "addiu $3, $0, 60\n"
    "syscall\n"
    "daddu $29, $2, $0\n"
    /* SetupHeap(end, -1) */
    "lui $4, %hi(D_0114CBCC)\n"
    "lui $5, 0\n"
    "addiu $4, $4, %lo(D_0114CBCC)\n"
    "addiu $5, $5, -1\n"
    "addiu $3, $0, 61\n"
    "syscall\n"
    "jal InitThread\n"
    "nop\n"
    "jal FlushCache\n"
    "daddu $4, $0, $0\n"
    "ei\n"
    "lui $2, %hi(D_00DBCE80)\n"
    "addiu $2, $2, %lo(D_00DBCE80)\n"
    "lw $4, 0x0($2)\n"
    "jal sysMain\n"
    "addiu $5, $2, 4\n"
    "j Exit\n"
    "daddu $4, $2, $0\n"
    ".set reorder\n"
    ".end func_00250008\n");

void sysCrtExit(void) {
    Exit(0);
}

/* Where the main thread returns to: ExitThread. */
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_002500C0\n"
    ".ent func_002500C0\n"
    "func_002500C0:\n"
    "addiu $3, $0, 35\n"
    "syscall\n"
    ".end func_002500C0\n");
