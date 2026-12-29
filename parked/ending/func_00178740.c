// Parked: score 385.
/* volatile in delay slots */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
    f32 unk10;
    s32 unk14;
    u8 *unk18;
    u8 *unk1C;
} Draw17FA40;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Sound17FA98;
typedef struct  {
    s32 active;
    f32 alpha;
    f32 depth;
    u32 color;
    f32 target;
    f32 step;
} Fade17FAB0;
extern s32 D_0017FA08;
extern u8 D_0017FA18[];
extern volatile Draw17FA40 D_0017FA40;
extern s32 D_0017FA6C;
extern s32 D_0017FA70;
extern s32 D_0017FA74;
extern s32 D_0017FA78;
extern s32 D_0017FA7C;
extern Sound17FA98 D_0017FA98;
extern Fade17FAB0 endingFade;
extern void *D_0017FAC8;
extern s32 D_0017FC34;
extern u8 D_0017FC38[];
extern u8 D_0017FC98[];
extern void *D_0018285C;

void func_00178CC8(void);
void func_00178FA8(void);
void func_001796F8(void);
void func_001797E0(void);
void func_0017BEB0(Sound17FA98 *);
s32 SoundPlayOnce(s32);
void func_0017D1D0(Fade17FAB0 *);

void func_00178740(void) {
    s32 voice;
    f32 scale;
    switch (syCblCheckBroadcast()) {
        case 1:
            scale = 1.0f;
            voice = 1;
            break;
        case 0:
            scale = 0.91f;
            voice = 0x38;
            break;
        case 2:
            scale = 1.09f;
            D_0017FC34 = 1;
            voice = 0x3A;
            break;
    }
    njChangeSystem(voice, 0, (s32) scale);
    (*((void (**)(s32, s32)) func_002510C0_4Slot))(0xF, 6);
    njSetBackColor(0, 0, 0);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    func_0025F2C8(&D_0017FA6C, &D_0017FA70);
    D_0017FA74 = njCalcTexture(0);
    D_0017FA7C = njCalcTexture(2);
    D_0017FA78 = njCalcTexture(1);
    njInitPrint(0, 0, 0);
    (*((void (**)(s32)) njPrintSizeSlot))(0x10);
    (*((void (**)(s32)) njPrintColorSlot))(D_0017FA08);
    D_0017FAC8 = (*((s32 *(**)(s32)) memAllocSlot))(0x5000);
    njInitTextureBuffer(D_0017FAC8, 0x5000);
    (*((void (**)(u8 *, s32)) njInitTextureSlot))(D_0017FC98, 0x80);
    (*((void (**)(void (*)(void))) njSetVSyncFunctionSlot))(func_00178CC8);
    func_001797E0();
    D_0017FA40.unk14 = 0;
    D_0017FA40.unk18 = D_0017FC38;
    D_0017FA40.unkC = 1.0f;
    D_0017FA40.unk10 = 1.0f;
    D_0017FA40.unk1C = D_0017FA18;
    D_0018285C = (*((s32 *(**)(s32)) memAllocSlot))(0x4000);
    D_0017FA98.unkC = -1;
    D_0017FA98.unk0 = -1;
    D_0017FA98.unk10 = -1;
    D_0017FA98.unk4 = -1;
    func_0017BEB0(&D_0017FA98);
    D_0017FA98.unk0 = SoundPlayOnce(0x6C1);
    func_00178FA8();
    func_001796F8();
    endingFade.active = 1;
    endingFade.alpha = 1.0f;
    endingFade.depth = -1.0f;
    endingFade.step = -0.15f;
    endingFade.color = 0;
    endingFade.target = 0.0f;
    func_0017D1D0(&endingFade);
    njFadeDisable();
}
