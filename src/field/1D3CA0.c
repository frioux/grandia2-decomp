#include "common.h"

extern s32 FieldScratchAlloc(s32);
extern void *D_00246D88[];

void func_001D3CA0(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) D_00246D88[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FieldScratchAlloc(arg0 * 0xBC);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) D_00246D88[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) D_00246D88[0]) + 0)) = 0;
        *((s32 *) (((u8 *) D_00246D88[0]) + 4)) = 0;
    }
}

extern struct { u8 *base; u8 *next; } D_00238C90;
extern u8 D_0023A1A8[];
extern s32 *D_00246D90;
extern s32 func_002093F8(void *p);
extern s32 func_00209718(void);

void func_001D3CF8(void) {
    func_002093F8(D_0023A1A8);
    func_00209718();
    D_00238C90.next = D_00238C90.base;
    *D_00246D90 = 0;
}
