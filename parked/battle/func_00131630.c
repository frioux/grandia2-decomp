/* Parked: score 802. Loads two texture lists of a pack; register allocation and the mask constant differ. */
#include "common.h"
#include "battle.h"

extern u32 *D_0016F548;
extern u32 *D_0016F54C;
extern u32 *D_0016F550;
extern u32 *D_0016F554;
extern void *PackEntry(void *, s32);
extern u32 *func_0010F748(void *);
extern void func_0010F878(void *, u32 *);

/* Loads two texture lists of a pack. */
void func_00131630(void *pack) {
    void *entry;

    entry = PackEntry(pack, 7);
    D_0016F54C = func_0010F748(&entry);
    D_0016F548 = func_0010F748(&entry);
    *D_0016F548 &= 0xFFFFFFF8;
    entry = PackEntry(pack, 8);
    D_0016F554 = func_0010F748(&entry);
    D_0016F550 = func_0010F748(&entry);
    *D_0016F550 &= 0xFFFFFFF8;
    func_0010F878(pack, D_0016F54C);
    func_0010F878(pack, D_0016F554);
}
