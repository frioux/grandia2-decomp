#include "common.h"

extern void njExitTexture();
extern void njReleaseTextureAll();
extern void njStopDisplay();
extern void njPrintC(s32, s32 *);
extern void sprintf(s32 *, s32 *, s32, s32);
extern s32 D_002AF4E8;
extern s32 D_002AF4EC;
extern s32 sysWarningMode;
extern s32 sysWarningText;
extern s32 D_003FAAF8;

void sysWarningExit(void) {
    njExitTexture();
    njStopDisplay();
    njReleaseTextureAll();
}

void sysWarningPrintStatus(void) {
    if (sysWarningMode == 1) {
        sprintf(&sysWarningText, &D_003FAAF8, D_002AF4E8, D_002AF4EC);
        njPrintC(0x14000F, &sysWarningText);
    }
}

typedef struct {
    s32 unk0[2];
    u32 held;
    s32 unkC;
    u32 trigger;
} P;
extern P *padGetPeripheral(s32);
extern void sysWarningPrintStatus(void);
extern void njSetTexture(u8 *);
extern u8 sysTextTexlist[];
extern u8 sysTextQuad[];
extern void njDrawTexture(u8 *, s32, s32, s32);

s32 sysWarningStep(void) {
    P *p = padGetPeripheral(1);

    if ((p->held & 0x60E) == 0x60E) {
        return -2;
    }
    if (!(p->trigger & 8)) {
        sysWarningPrintStatus();
        njSetTexture(sysTextTexlist);
        njDrawTexture(sysTextQuad, 4, 0, 0);
        return 0;
    }
    return -1;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} W;
extern W sysWarningFontGlyphs;
extern W *sysTextFont;
extern void *sysTextImage;
extern u8 sysTextTexInfo[], sysTextTexName[], sysTextTexlist[];
extern s32 sysBiosFontGetData(s32);
extern void *memAlloc(s32);
extern void njSetTextureInfo(u8 *, void *, s32, s32, s32);
extern void njSetTextureName(u8 *, u8 *, s32, s32);
extern void njLoadTexture(u8 *);
extern void njSetTexture(u8 *);
extern void sysFill32(void *, u32, s32);
extern void njReLoadTextureNum(s32, void *, s32, s32);
extern void sysWarningQuadInit(s32, s32);

void sysWarningTextInit(void) {
    sysTextFont = &sysWarningFontGlyphs;
    sysTextFont->unk0 = sysBiosFontGetData(0);
    sysTextFont->unk4 = 4;
    sysTextImage = memAlloc(0x100000);
    njSetTextureInfo(sysTextTexInfo, sysTextImage, 0x900, 0x400, 0x200);
    njSetTextureName(sysTextTexName, sysTextTexInfo, 0, 0x40800000);
    njLoadTexture(sysTextTexlist);
    njSetTexture(sysTextTexlist);
    sysFill32(sysTextImage, 0x80008000, 0x40000);
    njReLoadTextureNum(0, sysTextImage, 0x40000000, 0);
    sysWarningQuadInit(0, 0);
}
