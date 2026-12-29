/*
 * The warning screen shown before the game can run (no memory card, disc out),
 * with its text drawn from the console's own font into a texture.
 */
#include "pd_pad.h"
#include "sys_text.h"
#include "system.h"

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} TextureVertex;

typedef struct {
    TextureVertex p[4];
} TextureQuad;

extern s32 sysWarningMode;
extern char sysWarningText[];
extern s32 D_002AF4E8;
extern s32 D_002AF4EC;
extern SysTextFont sysWarningFontGlyphs;
extern u8 sysWarningTexMemList[];
extern u8 sysTextTexlist[];
extern u8 sysTextTexInfo[];
extern u8 sysTextTexName[];
extern TextureQuad sysTextQuad;
extern char D_003FAA68[], D_003FAA90[], D_003FAAB8[], D_003FAAD8[], D_003FAAF8[];

extern void vmsLcdUpdateBoot(void);
extern s32 gdFsGetDrvStat(void);
extern void func_00255678(void);
extern u32 syCblCheckCable(void);
extern void syBtExit(void);
extern s32 sysBiosFontGetData(s32);
extern s32 sprintf(char *, const char *, ...);
extern void njChangeSystem(s32, s32, s32);
extern void njInitPrint(s32, s32, s32);
extern void njInitTexture(void *memory, s32 count);
extern void njInitVertexBuffer(s32, s32, s32, s32, s32);
extern void njPrintSize(s32);
extern void njPrintC(s32 position, const char *text);
extern void njSetBackColor(s32, s32, s32);
extern void njSetBorderColor(s32);
extern void njWaitVSync(void);
extern void njStopDisplay(void);
extern void njExitTexture(void);
extern void njReleaseTextureAll(void);
extern void njSetTexture(void *list);
extern void njDrawTexture(void *quad, s32 count, s32 number, s32 transparent);
extern void njSetTextureInfo(void *info, void *image, s32, s32, s32);
extern void njSetTextureName(void *name, void *file, s32 index, s32 attributes);
extern void njLoadTexture(void *list);
extern void njReLoadTextureNum(s32, void *, s32, s32);

void sysWarningInit(void);
void sysWarningExit(void);
s32 sysWarningStep(void);
void sysWarningTextInit(void);
void sysWarningTextFree(void);
void sysWarningQuadInit(); /* called with two zeros it does not take */

/* Shows the warning (mode 0: no memory card; 1: the disc is out) until start,
 * a soft reset or the disc changes. */
s32 sysWarningScreen(s32 mode) {
    s32 choice;

    sysWarningMode = mode;
    sysWarningInit();
    sysWarningTextInit();
    if (mode == 0) {
        sysDrawFontString(D_003FAA68, 0x80, 0x80);
        sysDrawFontString(D_003FAA90, 0x80, 0xA0);
        sysDrawFontString(D_003FAAB8, 0x80, 0xE0);
    } else {
        sysDrawFontString(D_003FAAD8, 0x80, 0x80);
        sysDrawFontString(D_003FAAB8, 0x80, 0xE0);
    }
    while (1) {
        choice = sysWarningStep();
        njWaitVSync();
        vmsLcdUpdateBoot();
        if (choice == -1) {
            break;
        }
        if (choice == -2) {
            break;
        }
        choice = gdFsGetDrvStat();
        if (choice == 6 || choice == 0) {
            func_00255678();
        }
        if (choice == 6) {
            choice = -2;
            break;
        }
        choice = -2;
    }
    sysWarningTextFree();
    if (choice == -1) {
        choice = 0;
    }
    sysWarningExit();
    if (sysWarningMode == 1) {
        syBtExit();
    }
    return choice;
}

void sysWarningInit(void) {
    s32 two; /* matching quirk: keeps the two tests from folding into "< 2" */
    s32 mode;
    u32 cable;

    njSetBorderColor(0);
    cable = syCblCheckCable();
    mode = 0x38;
    if (cable != (two = 2) && cable < 3U) {
        mode = cable == 0 ? 1 : 0x38;
    }
    njChangeSystem(mode, 0, 1);
    njSetBackColor(0, 0, 0);
    njInitVertexBuffer(0xFFF3CB00, 0, 0x30D40, 0, 0);
    njInitTexture(sysWarningTexMemList, 0x40);
    njInitPrint(0, 0, 0);
    njPrintSize(0xC);
}

void sysWarningExit(void) {
    njExitTexture();
    njStopDisplay();
    njReleaseTextureAll();
}

/* The two counters shown while the disc is out. */
void sysWarningPrintStatus(void) {
    if (sysWarningMode == 1) {
        sprintf(sysWarningText, D_003FAAF8, D_002AF4E8, D_002AF4EC);
        njPrintC(0x14000F, sysWarningText);
    }
}

/* One frame: -1 on start, -2 on the soft reset buttons. */
s32 sysWarningStep(void) {
    Peripheral *pad = padGetPeripheral((void *)1);

    if ((pad->on & 0x60E) == 0x60E) {
        return -2;
    }
    if (!(pad->press & 8)) {
        sysWarningPrintStatus();
        njSetTexture(sysTextTexlist);
        njDrawTexture(&sysTextQuad, 4, 0, 0);
        return 0;
    }
    return -1;
}

/* The image the warning's text is drawn into and the quad that shows it. */
void sysWarningTextInit(void) {
    sysTextFont = &sysWarningFontGlyphs;
    sysTextFont->data = (u8 *)sysBiosFontGetData(0);
    sysTextFont->type = 4;
    sysTextImage = memAlloc(0x100000);
    njSetTextureInfo(sysTextTexInfo, sysTextImage, 0x900, 0x400, 0x200);
    njSetTextureName(sysTextTexName, sysTextTexInfo, 0, 0x40800000);
    njLoadTexture(sysTextTexlist);
    njSetTexture(sysTextTexlist);
    sysFill32(sysTextImage, 0x80008000, 0x40000);
    njReLoadTextureNum(0, sysTextImage, 0x40000000, 0);
    sysWarningQuadInit(0, 0);
}

void sysWarningTextFree(void) {
    memFree(sysTextImage);
}

void sysWarningQuadInit(void) {
    sysTextQuad.p[0].x = 0.0f;
    sysTextQuad.p[0].y = 0;
    sysTextQuad.p[0].z = 0.5f;
    sysTextQuad.p[0].u = 0;
    sysTextQuad.p[0].v = 0;
    sysTextQuad.p[0].color = 0xFFFFFFFF;
    sysTextQuad.p[1].x = sysTextQuad.p[0].x;
    sysTextQuad.p[1].y = 512.0f;
    sysTextQuad.p[1].z = 0.5f;
    sysTextQuad.p[1].u = sysTextQuad.p[0].x;
    sysTextQuad.p[1].v = 1.0f;
    sysTextQuad.p[1].color = 0xFFFFFFFF;
    sysTextQuad.p[2].x = 1024.0f;
    sysTextQuad.p[2].y = sysTextQuad.p[0].x;
    sysTextQuad.p[2].z = 0.5f;
    sysTextQuad.p[2].u = 1.0f;
    sysTextQuad.p[2].v = sysTextQuad.p[0].x;
    sysTextQuad.p[2].color = 0xFFFFFFFF;
    sysTextQuad.p[3].x = 1024.0f;
    sysTextQuad.p[3].y = 512.0f;
    sysTextQuad.p[3].z = 0.5f;
    sysTextQuad.p[3].u = 1.0f;
    sysTextQuad.p[3].v = 1.0f;
    sysTextQuad.p[3].color = 0xFFFFFFFF;
}
