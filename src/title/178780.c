#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Slots178780;
typedef struct  {
    s32 active;
    f32 alpha;
    f32 depth;
    u32 color;
    f32 target;
    f32 step;
} Fade;
extern s32 gTitleDebugColor;
extern u8 gTitleCardFlags[];
extern s32 gTitleDebugNumber;
extern NJS_SPRITE gTitleSprite;
extern s32 D_00187AC4;
extern s32 D_00187AC8;
extern s32 D_00187ACC;
extern s32 D_00187AD0;
extern s32 D_00187AD4;
extern Slots178780 gTitleSoundHandles;
extern Fade titleFade;
extern void *gTitleTextureBuffer;
extern NJS_TEXLIST titleScreenTexList;
extern s32 D_00187C70[4][3];
extern u8 gTitleTexMemList[];
extern s32 *gTitleSaveData;
extern void *gTitleWorkBuffer;
extern NJS_TEXANIM gTitleTexAnims;
extern void TitleVsyncCallback(void);
extern void TitleLoadResources(void);
extern void TitleLoadDirectories();
extern void CardInit();
extern void CardAllocBuffers();
extern void CardCheckPorts();
extern void TextInit();
extern void SoundInit();
extern s32 SoundPlayOnce();
extern void TitleLoadIni(void);

void TitleInit(void) {
    s32 *flags;
    s32 mode;
    f32 scale;
    s32 i;
    s32 j;
    switch (syCblCheckBroadcast()) {
    case 1:
        scale = 1.0f;
        mode = 1;
        break;
    case 0:
        mode = 0x38;
        scale = 0.91f;
        break;
    case 2:
        mode = 0x3A;
        scale = 1.09f;
        break;
    }
    njChangeSystem(mode, 0, scale);
    (*((void (**)(s32, s32)) func_002510C0_4Slot))(0xF, 6);
    njAdjustDisplay(0, 0);
    njSetBackColor(0, 0, 0);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    syMallocStat(&D_00187AC4, &D_00187AC8);
    D_00187ACC = njCalcTexture(0);
    D_00187AD4 = njCalcTexture(2);
    D_00187AD0 = njCalcTexture(1);
    njInitPrint(0, 0, 0);
    (*((void (**)(s32)) njPrintSizeSlot))(0x10);
    (*((void (**)(s32)) njPrintColorSlot))(gTitleDebugColor);
    gTitleTextureBuffer = (*((s32 *(**)(s32)) memAllocSlot))(0x5000);
    njInitTextureBuffer(gTitleTextureBuffer, 0x5000);
    (*((void (**)(u8 *, s32)) njInitTextureSlot))(gTitleTexMemList, 0x80);
    (*((void (**)(s32)) njPrintColorSlot))(gTitleDebugColor);
    (*((void (**)(void (*)(void))) njSetVSyncFunctionSlot))(TitleVsyncCallback);
    flags = *((s32 **) 0x10400C);
    *flags &= ~1;
    TitleLoadDirectories();
    TitleLoadIni();
    TextInit();
    gTitleSprite.sx = 1.0f;
    gTitleSprite.ang = 0;
    gTitleSprite.sy = 1.0f;
    gTitleSprite.tlist = &titleScreenTexList;
    gTitleSprite.tanim = &gTitleTexAnims;
    CardInit();
    gTitleWorkBuffer = (*((s32 *(**)(s32)) memAllocSlot))(0x10000);
    (*((void (**)(void *, s32, s32)) memsetSlot))(gTitleWorkBuffer, 0, 0x10000);
    CardAllocBuffers();
    gTitleSoundHandles.unk4 = -1;
    gTitleSoundHandles.unkC = -1;
    gTitleSoundHandles.unk0 = -1;
    do {
        gTitleSoundHandles.unk10 = -1;
    } while (0); /* matching quirk */
    SoundInit();
    gTitleSoundHandles.unk0 = SoundPlayOnce(0x6BC);
    TitleLoadResources();
    gTitleDebugNumber = (*gTitleSaveData) & 0x7F;
    ((s32 (*)(void *, s32, s32)) (*((s32 *) 0x10199C)))(gTitleSaveData, 0, 0xE84);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            D_00187C70[i][j] = 0;
        }
    }
    titleFade.active = 1;
    titleFade.depth = 1.25f;
    titleFade.alpha = 1.0f;
    titleFade.color = 0;
    titleFade.target = 0.0f;
    titleFade.step = -0.06f;
    CardCheckPorts(0xFF, gTitleCardFlags);
    njFadeDisable();
}
