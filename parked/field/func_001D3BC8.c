/* Score 1080: the order of the pointer arithmetic and stores before the first call. */
#include "common.h"

extern s32 *D_00246D88;
extern s32 *D_00246D90;
extern struct {
    s32 unk0, unk4, unk8, unkC, unk10, unk14;
} D_0023A1A8;
extern struct {
    u8 *base;
    u8 *next;
    u8 *end;
} D_00238C90;
extern void func_002093F8(void *p);
extern u8 *func_002094E0(u8 *start, u8 *end, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

u8 *func_001D3BC8(u8 *mem) {
    s32 *head;
    u8 *p;
    u8 *area;

    head = (s32 *)mem;
    D_00246D88 = (s32 *)mem;
    head[0] = 0;
    mem += 0x800;
    *(s32 *)mem = 0;
    D_00246D90 = (s32 *)mem;
    head[1] = 0;
    mem += 0x1000;
    func_002093F8(&D_0023A1A8);
    D_0023A1A8.unk0 = 0x10;
    D_0023A1A8.unk4 = 0x20;
    D_0023A1A8.unk8 = 0x500;
    D_0023A1A8.unkC = 0x3E8;
    D_0023A1A8.unk10 = 0x140;
    D_0023A1A8.unk14 = 0x30;
    area = func_002094E0(mem, mem + 0x1C000, 0x20, 0x500, 0x3E8, 0x140);
    p = area + 0x17B00;
    D_00238C90.base = area;
    D_00238C90.end = p;
    D_00238C90.next = area;
    return p;
}
