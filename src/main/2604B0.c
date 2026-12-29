#include "common.h"

extern void vifAddMscnt();
extern void vifAddFlusha();
extern void vifUnpackWord(s32);

void vifRunZero(void) {
    vifUnpackWord(0);
    vifAddFlusha();
    vifAddMscnt();
}

extern u32 *gsPacketPtr;
extern u32 *vifDirectCodePtr;
extern s32 vifDirectCount;
extern void vifAlignQword(void);

void vifDirectBegin(void) {
    if (!((u32)gsPacketPtr & 0xF)) {
        *gsPacketPtr++ = 0;
    }
    vifAlignQword();
    vifDirectCodePtr = gsPacketPtr - 1;
    vifDirectCount = 0;
    gsPacketPtr += 0; /* forces the registers of the two stores above */
}

/* hand-written: append quadwords to the packet at gsPacketPtr */
void vifDirectAddQwords(void *src, s32 count) {
    asm volatile(
        ".set noreorder\n"
        "lui $7, 0x82\n"
        "lui $3, %%hi(gsPacketPtr)\n"
        "lw $2, 0xBA4($7)\n"
        "addiu $3, $3, %%lo(gsPacketPtr)\n"
        "addu $2, $2, $5\n"
        "sw $2, 0xBA4($7)\n"
        "lw $2, 0x0($3)\n"
        "1:\n"
        "lw $6, 0x0($4)\n"
        "sw $6, 0x0($2)\n"
        "lw $10, 0x4($4)\n"
        "sw $10, 0x4($2)\n"
        "lw $11, 0x8($4)\n"
        "sw $11, 0x8($2)\n"
        "lw $12, 0xC($4)\n"
        "sw $12, 0xC($2)\n"
        "addi $5, $5, -1\n"
        "addiu $4, $4, 0x10\n"
        "addiu $2, $2, 0x10\n"
        "bgtz $5, 1b\n"
        "nop\n"
        "sw $2, 0x0($3)\n"
        ".set reorder\n"
        : : );
}
