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
extern s32 gEndingSoundHandles;
extern u8 endingFade[];
extern s32 gEndingResult;
extern s32 D_0017FC34;
extern u8 endingTexList[];
extern u32 D_0017FC4C;
extern s32 gEndingLineNumber;

void FadeBegin(s32);
void FadeDraw(u8 *);
void SoundUpdateSlots(void);
void SoundPlay(s32, s32);
void SoundSetVolume(s32, s32, s32);
void SoundStopAll(void);
void EndingDrawLines(void);
s32 EndingNextLine(void);

s32 EndingUpdate(void) {
    s8 status[0x10];
    sdUpdate();
    (*((void (**)(s32)) njTextureFilterModeSlot))(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    (*((s32 (**)(s32, s8 *)) sdGetStatusSlot))(gEndingSoundHandles, status);
    if (status[0] == 2) {
        SoundPlay(gEndingSoundHandles, 0x6C1);
        SoundSetVolume(gEndingSoundHandles, 0xFF, 0);
    }
    D_0017FC4C = (*((s32 (**)(s32)) padGetPeripheralSlot))(1);
    D_0017FA40.unk0 = 0;
    D_0017FA40.unk18 = endingTexList;
    (*((void (**)(volatile Draw17FA40 *, s32, s32, f32)) njDrawSprite2DSlot))(&D_0017FA40, 0, 0x21, -32.0f);
    D_0017FA40.unk4 = 0;
    EndingDrawLines();
    FadeDraw(endingFade);
    SoundUpdateSlots();
    D_0017FA00++;
    if (D_0017FC34 == 1) {
        if ((D_0017FA00 % 20) == 0) {
            if (D_0017FA18.count >= 0x14) {
                D_0017FA18.count = 0;
            }
            if (EndingNextLine() == 0) {
                D_0017FA04++;
            } else {
                D_0017FA18.count++;
                gEndingLineNumber++;
            }
        }
    } else {
        if ((D_0017FA00 % 24) == 0) {
            if (D_0017FA18.count >= 0x18) {
                D_0017FA18.count = 0;
            }
            if (EndingNextLine() == 0) {
                D_0017FA04++;
            } else {
                D_0017FA18.count++;
                gEndingLineNumber++;
            }
        }
    }
    if (D_0017FA04 == 0x2C) {
        FadeBegin(1);
    } else
        if (D_0017FA04 >= 0x2F) {
        gEndingResult = 3;
        SoundStopAll();
        return -1;
    }
    return 0;
}
