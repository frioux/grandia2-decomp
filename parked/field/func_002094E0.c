/* score 3140 - 11 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct  {
    s32 count0;
    s32 count1;
    s32 count2;
    s32 count3;
    s32 count4;
    s32 count5;
    u8 *data18;
    u8 *data1C;
    u8 *data20;
    u8 *data24;
    u8 *data28;
    u8 *data2C;
    u8 *data30;
    u8 *data34;
    u8 *data38;
    u8 *data3C;
    u8 *data40;
    u8 *data44;
} S23A878;
extern S23A878 *D_0023A878;

u8 *func_002094E0(u32 *p) {
    S23A878 *a = D_0023A878;
    s32 temp_new;
    *((s32 *) p) = 0;
    a->data18 = p;
    p += (((u32) ((((a->count0 * 0x1C) + 4) & 0x1F) ? ((((a->count0 * 0x1C) + 0x2) & (~0x1F)) + 0x20) : ((a->count0 * 0x1C) + 4))) >> 2) << 2;
    *((s32 *) p) = 0;
    a->data1C = p;
    p += (((u32) ((!(((a->count1 << 7) + 4) & 0x1F)) ? ((a->count1 << 7) + 4) : ((((a->count1 << 7) + 4) & (~0x1F)) + 0x20))) >> 2) << 2;
    *((s32 *) p) = 0;
    a->data20 = p;
    p += (((u32) ((((a->count2 * 0x44) + 4) & 0x1F) ? ((((a->count2 * 0x44) + 0x2) & (~0x1F)) + 0x20) : ((a->count2 * 0x44) + 4))) >> 2) << 2;
    a->data24 = p;
    a->data28 = p;
    p += (((u32) (((a->count3 << 2) & 0x1F) ? (((a->count3 << 2) & (~0x1F)) + 0x20) : (a->count3 << 2))) >> 2) << 2;
    a->data2C = p;
    a->data30 = p;
    a->data34 = p;
    temp_new = ((u32) (((a->count4 << 0x2) & 0x1F) ? (((a->count4 << 4) & (~0x1F)) + 0x20) : (a->count4 << 4))) >> 2;
    p += temp_new << 2;
    D_0023A878->data38 = p;
    a->data3C = p;
    a->data40 = p;
    p += (((u32) (((a->count5 * 0xC) & 0x1F) ? (((a->count5 * 0xC) & (~0x1F)) + 0x20) : (a->count5 * 0xC))) >> 2) << 2;
    a->data44 = p;
    return p;
}
