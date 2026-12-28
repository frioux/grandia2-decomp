#include "common.h"

void func_002A4EE0(void);
s64 func_002A4F20(void);
s32 func_00285A80(s32);
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
} Info;
Info *func_00285710(void);
s32 func_00285A80(s32 arg0) {
    Info *gp;
    s64 r;

    gp = func_00285710();
    if (gp->unk8 == 0) {
        func_002A4EE0();
        if (gp->unk0 == 1) {
            return (*(volatile u64 *)0x12001000 >> 13) & 1;
        }
    } else {
        r = (func_002A4F20() >> 13) & 1;
        if (gp->unk0 == 1) {
            return r;
        }
    }
    return 1;
}
