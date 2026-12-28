/* Parked: score 385. Battle set-up; only the order of the last stores and of a loop set-up differ. */
#include "common.h"

typedef struct  {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} Color108AF0;
typedef struct  {
    u8 pad0[0x220];
    void *buffer;
} Arg108AF0;
typedef struct  {
    f32 unk0;
    s32 unk4;
    s32 unk8;
} Unk1656D0;
extern s32 D_0016189C;
extern s32 btlStartMode;
extern Arg108AF0 *D_00161804;
extern void *D_00161878;
extern s32 gSpecialBattle;
extern u8 btlOptions[];
extern u8 D_001655C8[];
extern s32 D_00161894;
extern s32 D_00161884;
extern s32 D_001656DC;
extern s32 D_00161888;
extern s32 D_0016188C;
extern s32 D_00161890;
extern s32 D_00164B48;
extern s32 D_00165640;
extern s32 D_00165644;
extern s32 btlFrameCount;
extern s32 D_00165678;
extern f32 D_001655AC;
extern Unk1656D0 D_001656D0;
extern volatile s32 D_0016C31C;
extern f32 D_0016C320;
extern void func_00108A78(void);
extern void func_0010F378(void);
extern void func_00144860(void);
extern void func_0010A3D8(void);
extern void func_0010A498(void);
extern void func_0012AFA0(void);
extern void SoundLoadBanks(void);
extern void BattleLoad(void);
extern void func_001259E8(void);
extern void func_001215C0(void);
extern void func_00124B08(void);
extern void func_00125068(void);
extern void func_0011A088(void);
extern void func_0012F148(void);
extern void func_0015DF58(void);
extern void func_001392C0(void);
extern void func_0011F670(void);
extern void func_00120588(void);
extern void PtclBtlDustInit(void);
extern void func_0013D840(void);
extern void func_001330D0(void);
extern void func_001158A0(void);
extern void func_00117828(void);
extern void func_00118230(void);
extern void TutorialLoad(void);
extern void func_00131708(void);
extern void func_0012D040(void);
extern void func_00147D20(void);

void func_00108AF0(void) {
    Color108AF0 color;
    s32 width;
    s32 height;
    s32 i;
    u8 *p;
    D_0016189C = 0;
    if (btlStartMode != 0) {
        func_00108A78();
    }
    func_0010F378();
    func_00144860();
    if (btlStartMode == 0) {
        void *spare;
        ((void (*)(s32 *, s32 *)) (*((s32 *) 0x1017B8)))(&width, &height);
        spare = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(height + 0xFFDFFFE0);
        D_00161878 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x200000);
        ((void (*)(void *)) (*((s32 *) 0x101798)))(spare);
    } else {
        D_00161878 = D_00161804->buffer;
        D_00161804->buffer = (void *) 0;
    }
    ((void (*)(s32)) (*((s32 *) 0x100594)))(0x100);
    ((void (*)(u32, s32)) (*((s32 *) 0x10097C)))(0xFFFFFFFF, 0);
    color.r = (color.g = (color.b = (color.a = 1.0f)));
    ((void (*)(Color108AF0 *)) (*((s32 *) 0x100980)))(&color);
    ((void (*)(s32)) (*((s32 *) 0x100A5C)))(0);
    ((void (*)(s32)) (*((s32 *) 0x100A68)))(0);
    ((void (*)(s32)) (*((s32 *) 0x100A64)))(3);
    ((void (*)(s32)) (*((s32 *) 0x100968)))(0x80);
    ((void (*)(s32)) (*((s32 *) 0x100958)))(0);
    ((void (*)(s32, s32, s32)) (*((s32 *) 0x100954)))(0, 0, 0);
    gSpecialBattle = 0;
    if (btlStartMode != 0) {
        if (btlOptions[0x53F] & 1) {
            switch (btlOptions[0x544]) {
                case 1:
                    gSpecialBattle = 101;
                    break;
                case 2:
                    gSpecialBattle = 102;
                    break;
                case 3:
                    gSpecialBattle = 103;
                    break;
                case 5:
                    gSpecialBattle = 104;
                    break;
                default:
                    gSpecialBattle = 105;
                    break;
            }
            D_001655C8[0x10] = 1;
            D_001655C8[0x11] = 0;
            D_001655C8[0x12] = 0;
            D_001655C8[0x13] = 0;
        }
    } else {
        if ((D_001655C8[0x14] >= 31) && (D_001655C8[0x14] <= 35)) {
            gSpecialBattle = D_001655C8[0x14] + 70;
            do {
            }
            while (0);
            p = &D_001655C8[0x14];
            for (i = 7; i >= 0; i--, p++) {
                if ((*p) != 0) {
                    *p = 0x1B;
                }
            }
        }
    }
    D_00161894 = 0;
    func_0010A3D8();
    func_0010A498();
    if (btlStartMode != 0) {
        func_0012AFA0();
        if (D_00161884 < 0) {
            return;
        }
    }
    SoundLoadBanks();
    if (D_00161884 < 0) {
        return;
    }
    BattleLoad();
    if (D_00161884 < 0) {
        return;
    }
    func_001259E8();
    if (btlStartMode == 0) {
        func_0012AFA0();
        if (D_00161884 < 0) {
            return;
        }
    }
    func_001215C0();
    func_00124B08();
    func_00125068();
    func_0011A088();
    if (D_00161884 < 0) {
        return;
    }
    func_0012F148();
    func_0015DF58();
    func_001392C0();
    func_0011F670();
    func_00120588();
    PtclBtlDustInit();
    func_0013D840();
    if (D_00161884 < 0) {
        return;
    }
    func_001330D0();
    func_001158A0();
    func_00117828();
    func_00118230();
    TutorialLoad();
    if (D_00161884 < 0) {
        return;
    }
    func_00131708();
    func_0012D040();
    func_00147D20();
    D_00165640 = 1;
    D_0016C31C = 1;
    D_00161888 = 0;
    D_0016188C = 0;
    D_00161890 = 0;
    D_00164B48 = 0;
    D_00161884 = 0;
    D_00165644 = 0;
    btlFrameCount = 0;
    D_0016C320 = 0.0f;
    D_00165678 = 0;
    if (D_001656DC == 0) {
        D_001656D0.unk0 = D_001655AC;
    } else {
        D_001656D0.unk0 = 0.0f;
    }
    D_001656D0.unk4 = 0;
    D_001656D0.unk8 = 0;
    if (gSpecialBattle >= 101) {
        btlOptions[0x23] &= 0xF;
    }
    D_0016189C = 3;
}
