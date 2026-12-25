#include "common.h"

extern void MsgTick(s32);
extern void func_0019D180();
extern void func_001CBEF0(s8 *);
extern void func_001CC400(s8 *);
extern void *func_001CEE38(s32);
extern void func_001D4E18();
extern void func_001D4F90();
extern void func_001E0B70();
extern void func_001E11B0();
extern void func_001E3B18();
extern void func_001F2BE8();
extern void func_001F5CB0();
extern void func_001F60D0();
extern void func_001F6340();
extern void func_001F6620();
extern void func_001F7510();
extern s32 func_002074E8();
extern s32 func_00207778();
extern void func_0020DEB8();
extern void func_0020DF10();
extern void func_00213BF8();
extern void func_00222998();
extern void func_002288A8();
extern void func_0022C0E8();
extern void func_0022FB20();
extern s32 D_00239424;
extern u8 D_002397E8;
extern u8 D_002397EA;
extern s8 D_00239840;
extern u8 D_00239ECC;

void func_001F9C38(void) {
    void *temp_v0;
    if (func_00207778() == 0) {
        D_00239ECC += 1;
        func_0022C0E8();
        func_0022FB20();
        func_001CBEF0(&D_00239840);
        func_001D4F90();
        func_0020DF10();
        func_001F2BE8();
        func_001E3B18();
        func_00222998();
        func_001CC400(&D_00239840);
        func_001E0B70();
        func_001F60D0();
        func_001F6620();
        func_001F6340();
        func_001D4E18();
        func_001F7510();
        func_002288A8();
        if (D_00239424 != 0) {
            func_0019D180();
        }
        func_00213BF8();
        func_001F5CB0();
        if ((D_002397EA == 0) && (D_002397E8 != 2)) {
            MsgTick(2);
        }
        if (func_002074E8() != 0) {
            if (D_00239840 == 0) {
                D_00239840 = 1;
                temp_v0 = func_001CEE38(0);
                *((s32 *) (((u8 *) temp_v0) + 0x14)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x18)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x1C)) = 0;
            }
        } else
            if (D_00239840 == 1) {
            D_00239840 = 0;
        }
        func_001E11B0();
        func_0020DEB8();
        D_00239424 += 1;
    }
}

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 down;
    u32 pressed;
} Pad;
extern Pad *D_00239834;
extern s8 D_002397FF;

void func_001F9DC0(void) {
    if ((D_00239834->held & 0x200) && (D_00239834->pressed & 0x400)) {
        if (D_002397FF == 1) {
            D_002397FF = 0;
        } else {
            D_002397FF = 1;
        }
    }
    if (D_002397FF == 0) {
        if (D_00239834->down & 0x200) {
            func_001F9C38();
            return;
        }
    } else if (D_00239834->pressed & 4) {
        func_001F9C38();
    }
}
