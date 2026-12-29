// Parked: score 290.
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 *unk18;
} Draw17FA40;
typedef struct  {
    u8 unk0[0x24];
    s16 count;
} Text17FA18;
extern u32 D_0017FA00;
extern u32 D_0017FA04;
extern Text17FA18 D_0017FA18;
extern volatile Draw17FA40 D_0017FA40;
extern s32 D_0017FA98;
extern u8 endingFade[];
extern s32 D_0017FC24;
extern s32 D_0017FC34;
extern u8 D_0017FC38[];
extern u32 D_0017FC4C;
extern s32 D_00182890;

void func_00179438(s32);
void func_001794A0(u8 *);
void SoundUpdateSlots(void);
void func_0017C828(s32, s32);
void func_0017C898(s32, s32, s32);
void SoundStopAll(void);
void func_0017D278(void);
s32 func_0017D650(void);

s32 func_00178CF0(void) {
    s8 status[0x10];
    sdUpdate();
    (*((void (**)(s32)) njTextureFilterModeSlot))(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    (*((s32 (**)(s32, s8 *)) sdGetStatusSlot))(D_0017FA98, status);
    if (status[0] == 2) {
        func_0017C828(D_0017FA98, 0x6C1);
        func_0017C898(D_0017FA98, 0xFF, 0);
    }
    D_0017FC4C = (*((s32 (**)(s32)) padGetPeripheralSlot))(1);
    D_0017FA40.unk0 = 0;
    D_0017FA40.unk18 = D_0017FC38;
    (*((void (**)(volatile Draw17FA40 *, s32, s32, f32)) njDrawSprite2DSlot))(&D_0017FA40, 0, 0x21, -32.0f);
    D_0017FA40.unk4 = 0;
    func_0017D278();
    func_001794A0(endingFade);
    SoundUpdateSlots();
    D_0017FA00++;
    if (D_0017FC34 == 1) {
        if ((D_0017FA00 % 20) == 0) {
            if (D_0017FA18.count >= 0x14) {
                D_0017FA18.count = 0;
            }
            if (func_0017D650() == 0) {
                D_0017FA04++;
            } else {
                D_0017FA18.count++;
                D_00182890++;
            }
        }
    } else {
        if ((D_0017FA00 % 24) == 0) {
            if (D_0017FA18.count >= 0x18) {
                D_0017FA18.count = 0;
            }
            if (func_0017D650() == 0) {
                D_0017FA04++;
            } else {
                D_0017FA18.count++;
                D_00182890++;
            }
        }
    }
    if (D_0017FA04 == 0x2C) {
        func_00179438(1);
    } else
        if (D_0017FA04 >= 0x2F) {
        D_0017FC24 = 3;
        SoundStopAll();
        return -1;
    }
    return 0;
}
