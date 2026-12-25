#include "common.h"

extern void *D_0023A358;

void func_001925E8(s32 arg0) {
    *(s32 *)((u8 *)(D_0023A358) + 4) = (s32) (*(s32 *)((u8 *)(D_0023A358) + 4) + arg0);
}

void func_00192600(s32 arg0) {
    *(s32 *)((u8 *)(D_0023A358) + 4) = (s32) (*(s32 *)((u8 *)(D_0023A358) + 4) - arg0);
}

/* Reads a little-endian operand of a script or text code. */
u8 *MsgReadU16(u8 *p, u16 *value) {
    *value = *p++;
    *value += *p++ << 8;
    return p;
}

u8 *MsgReadU32(u8 *p, u32 *value) {
    *value = *p++;
    *value |= *p++ << 8;
    *value |= *p++ << 16;
    *value |= *p++ << 24;
    return p;
}
