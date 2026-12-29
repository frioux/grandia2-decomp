// Parked: score 705. Fewer table addresses are kept in saved registers than on the disc.
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Slots178780;
typedef struct  {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} View178780;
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
extern View178780 titleFade;
extern void *gTitleTextureBuffer;
extern u8 titleScreenTexList[];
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
    switch ((*((s32 (**)(void)) syCblCheckBroadcastSlot))()) {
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
    gTitleSprite.tlist = (NJS_TEXLIST *) titleScreenTexList;
    gTitleSprite.tanim = &gTitleTexAnims;
    gTitleSprite.sx = 1.0f;
    gTitleSprite.ang = 0;
    gTitleSprite.sy = 1.0f;
    CardInit();
    gTitleWorkBuffer = (*((s32 *(**)(s32)) memAllocSlot))(0x10000);
    (*((void (**)(void *, s32, s32)) memsetSlot))(gTitleWorkBuffer, 0, 0x10000);
    CardAllocBuffers();
    gTitleSoundHandles.unk4 = -1;
    gTitleSoundHandles.unkC = -1;
    gTitleSoundHandles.unk0 = -1;
    do {
        gTitleSoundHandles.unk10 = -1;
    }
    while (0);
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
    titleFade.unk0 = 1;
    titleFade.unk14 = -0.06f;
    titleFade.unk8 = 1.25f;
    titleFade.unk4 = 1.0f;
    titleFade.unkC = 0;
    titleFade.unk10 = 0;
    CardCheckPorts(0xFF, gTitleCardFlags);
    njFadeDisable();
}
