/* Score 30: the order of two loads. */
#include "common.h"

extern struct { u8 *base; u8 *next; } vuMtxPool;
extern u8 D_0023A1A8[];
extern s32 *fldModelTable;
extern s32 *D_00246D90[];
extern void MdlPoolSelect(void *p);
extern void func_0020D460(void);
extern void func_00209678(void);

void FrameListsReset(void) {
    s32 *x;
    s32 *y;
    u8 *z;

    MdlPoolSelect(D_0023A1A8);
    func_0020D460();
    func_00209678();
    x = fldModelTable;
    z = vuMtxPool.base;
    y = D_00246D90[0];
    *x = 0;
    vuMtxPool.next = z;
    *y = 0;
}
