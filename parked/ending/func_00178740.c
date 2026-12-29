// Parked: score 280.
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
extern Sound17FA98 gEndingSoundHandles;
extern Fade17FAB0 endingFade;
extern void *gEndingTextureBuffer;
extern s32 D_0017FC34;
extern u8 endingTexList[];
extern u8 gEndingTexMemList[];
extern void *gEndingWorkBuffer;

void EndingVsyncCallback(void);
void EndingLoadResources(void);
void EndingInitTextTextures(void);
void TextInit(void);
void SoundInit();
s32 SoundPlayOnce(s32);
s32 EndingInitLineQuads();

void EndingInit(void) {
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
    syMallocStat(&D_0017FA6C, &D_0017FA70);
    D_0017FA74 = njCalcTexture(0);
    D_0017FA7C = njCalcTexture(2);
    D_0017FA78 = njCalcTexture(1);
    njInitPrint(0, 0, 0);
    (*((void (**)(s32)) njPrintSizeSlot))(0x10);
    (*((void (**)(s32)) njPrintColorSlot))(D_0017FA08);
    gEndingTextureBuffer = (*((s32 *(**)(s32)) memAllocSlot))(0x5000);
    njInitTextureBuffer(gEndingTextureBuffer, 0x5000);
    (*((void (**)(u8 *, s32)) njInitTextureSlot))(gEndingTexMemList, 0x80);
    (*((void (**)(void (*)(void))) njSetVSyncFunctionSlot))(EndingVsyncCallback);
    TextInit();
    D_0017FA40.unk14 = 0;
    D_0017FA40.unk18 = endingTexList;
    D_0017FA40.unkC = 1.0f;
    D_0017FA40.unk10 = 1.0f;
    D_0017FA40.unk1C = D_0017FA18;
    gEndingWorkBuffer = (*((s32 *(**)(s32)) memAllocSlot))(0x4000);
    gEndingSoundHandles.unkC = -1;
    gEndingSoundHandles.unk0 = -1;
    gEndingSoundHandles.unk10 = -1;
    gEndingSoundHandles.unk4 = -1;
    SoundInit();
    gEndingSoundHandles.unk0 = SoundPlayOnce(0x6C1);
    EndingLoadResources();
    EndingInitTextTextures();
    endingFade.active = 1;
    endingFade.alpha = 1.0f;
    endingFade.depth = -1.0f;
    endingFade.step = -0.15f;
    endingFade.color = 0;
    do {
    }
    while (0);
    endingFade.target = 0.0f;
    EndingInitLineQuads();
    njFadeDisable();
}
