/* Parked: score 510. Registers and the order of the struct stores differ. */
#include "common.h"

typedef struct {
    void *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 *unk1C;
} Info;

extern u8 D_00187C50[];
extern u8 D_0018CDB8[];
extern void func_0017EF48(Info *info, s32 arg);
extern void func_0017EB20(void *a, void *b, s32 c, s32 d);

void func_0017BD20(u8 *entry) {
    Info info = { D_00187C50, 0, 0x200, 0x18, 0, 0, 0x200, entry + 0xC };

    if (*info.unk1C != 0) {
        func_0017EF48(&info, 0x20);
    } else {
        func_0017EB20(D_0018CDB8, D_00187C50, 0, 0x200);
    }
}
