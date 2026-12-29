/*
 * The warning screen shown before the game can run (no memory card, disc out),
 * with its text drawn from the console's own font into a texture.
 */
#include "ninja_api.h"
#include "pd_pad.h"
#include "sys_text.h"
#include "system.h"

/* sysWarningScreen's modes */
#define SYS_WARNING_NO_CARD 0
#define SYS_WARNING_DISC 1

/* what sysWarningStep answers */
#define SYS_WARNING_STAY 0
#define SYS_WARNING_START (-1)
#define SYS_WARNING_RESET (-2)

typedef struct {
    NJS_TEXTURE_VTX p[4];
} TextureQuad;

extern s32 sysWarningMode;
extern char sysWarningText[];
extern s32 D_002AF4E8;
extern s32 D_002AF4EC;
extern SysTextFont sysWarningFontGlyphs;
extern u8 sysWarningTexMemList[];
extern NJS_TEXLIST sysTextTexlist;
extern NJS_TEXINFO sysTextTexInfo;
extern NJS_TEXNAME sysTextTexName;
extern TextureQuad sysTextQuad;

extern void vmsLcdUpdateBoot(void);
extern void func_00255678(void);
extern s32 sysBiosFontGetData(s32);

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
    if (mode == SYS_WARNING_NO_CARD) {
        sysDrawFontString(STR_003FAA68, 0x80, 0x80);
        sysDrawFontString(STR_003FAA90, 0x80, 0xA0);
        sysDrawFontString(STR_003FAAB8, 0x80, 0xE0);
    } else {
        sysDrawFontString(STR_003FAAD8, 0x80, 0x80);
        sysDrawFontString(STR_003FAAB8, 0x80, 0xE0);
    }
    while (1) {
        choice = sysWarningStep();
        njWaitVSync();
        vmsLcdUpdateBoot();
        if (choice == SYS_WARNING_START) {
            break;
        }
        if (choice == SYS_WARNING_RESET) {
            break;
        }
        choice = gdFsGetDrvStat();
        if (choice == GDD_DRVSTAT_OPEN || choice == GDD_DRVSTAT_BUSY) {
            func_00255678();
        }
        if (choice == GDD_DRVSTAT_OPEN) {
            choice = SYS_WARNING_RESET;
            break;
        }
        choice = SYS_WARNING_RESET;
    }
    sysWarningTextFree();
    if (choice == SYS_WARNING_START) {
        choice = 0;
    }
    sysWarningExit();
    if (sysWarningMode == SYS_WARNING_DISC) {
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
    if (sysWarningMode == SYS_WARNING_DISC) {
        sprintf(sysWarningText, STR_003FAAF8, D_002AF4E8, D_002AF4EC);
        njPrintC(0x14000F, sysWarningText);
    }
}

/* One frame: -1 on start, -2 on the soft reset buttons. */
s32 sysWarningStep(void) {
    PDS_PERIPHERAL *pad = padGetPeripheral((void *)1);

    if ((pad->on & PAD_SOFT_RESET) == PAD_SOFT_RESET) {
        return SYS_WARNING_RESET;
    }
    if (!(pad->press & PDD_DGT_ST)) {
        sysWarningPrintStatus();
        njSetTexture(&sysTextTexlist);
        njDrawTexture(sysTextQuad.p, 4, 0, 0);
        return SYS_WARNING_STAY;
    }
    return SYS_WARNING_START;
}

/* The image the warning's text is drawn into and the quad that shows it. */
void sysWarningTextInit(void) {
    sysTextFont = &sysWarningFontGlyphs;
    sysTextFont->data = (u8 *)sysBiosFontGetData(0);
    sysTextFont->type = 4;
    sysTextImage = memAlloc(0x100000);
    njSetTextureInfo(&sysTextTexInfo, sysTextImage, 0x900, 0x400, 0x200);
    njSetTextureName(&sysTextTexName, &sysTextTexInfo, 0, NJD_TEXATTR_TYPE_MEMORY | NJD_TEXATTR_GLOBALINDEX);
    njLoadTexture(&sysTextTexlist);
    njSetTexture(&sysTextTexlist);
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
    sysTextQuad.p[0].col.color = 0xFFFFFFFF;
    sysTextQuad.p[1].x = sysTextQuad.p[0].x;
    sysTextQuad.p[1].y = 512.0f;
    sysTextQuad.p[1].z = 0.5f;
    sysTextQuad.p[1].u = sysTextQuad.p[0].x;
    sysTextQuad.p[1].v = 1.0f;
    sysTextQuad.p[1].col.color = 0xFFFFFFFF;
    sysTextQuad.p[2].x = 1024.0f;
    sysTextQuad.p[2].y = sysTextQuad.p[0].x;
    sysTextQuad.p[2].z = 0.5f;
    sysTextQuad.p[2].u = 1.0f;
    sysTextQuad.p[2].v = sysTextQuad.p[0].x;
    sysTextQuad.p[2].col.color = 0xFFFFFFFF;
    sysTextQuad.p[3].x = 1024.0f;
    sysTextQuad.p[3].y = 512.0f;
    sysTextQuad.p[3].z = 0.5f;
    sysTextQuad.p[3].u = 1.0f;
    sysTextQuad.p[3].v = 1.0f;
    sysTextQuad.p[3].col.color = 0xFFFFFFFF;
}
