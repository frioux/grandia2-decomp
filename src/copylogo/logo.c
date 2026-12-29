/*
 * The logo program: one full-screen picture, faded in, held and faded out,
 * then the movie program.
 */
#include "common.h"
#include "field_draw.h"
#include "field_pad.h"
#include "fade.h"
#include "slots.h"
#include "programs.h"

/* gLogoStep */
enum {
    LOGO_START,
    LOGO_FADING_IN,
    LOGO_HELD,
    LOGO_FADING_OUT,
    LOGO_END,
    LOGO_DONE = -1
};

extern u16 gLogoNumber; /* which picture */
extern s32 gLogoArg;
extern s32 gLogoHoldFrames; /* keep: LogoUpdate reads its low half */
extern s32 gLogoStep;
extern s16 gLogoTimer;
extern s8 gLogoDrawArg;
extern s8 gLogoFading; /* what FadeUpdate last returned */
extern FieldPad *gLogoPad;
extern u32 gLogoFrames;
extern void *gLogoTexBuffer;
extern u8 gLogoTexMemList[];
extern u8 gLogoTexName[];
extern u8 gLogoTexList[];
extern NJS_SPRITE gLogoSprite;
extern NJS_TEXANIM gLogoTexAnim[];

extern void __main(void);
void LogoLoad(void);
void LogoRelease(void);
void LogoDraw(s8 unused);
s32 LogoUpdate(void);

/* shows the logo and returns the movie program, with movie 1 */
s32 CopylogoMain(s32 argument) {
    s32 result;

    __main();
    gLogoArg = argument;
    gLogoNumber = argument;
    gLogoHoldFrames = 0xF0;
    LogoLoad();
    do {
        result = LogoUpdate();
        njWaitVSync();
        if (result == -2) {
            syBtExit();
        }
    } while (result == 0);
    LogoRelease();
    return NEXT_PROGRAM(PROGRAM_MOVIE, 1);
}

/* sets the video mode and loads the picture */
void LogoLoad(void) {
    s32 mode = 0x38;
    f32 scale;

    njSetBorderColor(0xFF000000);
    njSetBackColor(0, 0, 0);
    switch (syCblCheckBroadcast()) {
    case 1:
        scale = 1.0f;
        mode = 1;
        break;
    case 0:
        scale = 0.91f;
        break;
    case 2:
        scale = 1.09f;
        mode = 0x3A;
        break;
    }
    njSetAspect(1.0f, scale);
    njChangeSystem(mode, 0, 1);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    (*(void (**)(char *))gdFsChangeDirSlot)(STR_0010AD00);
    gdFsChangeDir(STR_0010AD08);
    (*(void (**)(void *, s32))njInitTextureSlot)(gLogoTexMemList, 0x80);
    gLogoTexBuffer = (*(void *(**)(s32))memAllocSlot)(0x100020);
    njInitTextureBuffer(gLogoTexBuffer, 0x100020);
    switch (gLogoNumber) {
    case 0:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(gLogoTexName, STR_0010AD10, 0, NJD_TEXATTR_GLOBALINDEX);
        break;
    case 1:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(gLogoTexName, STR_0010AD20, 0, NJD_TEXATTR_GLOBALINDEX);
        break;
    case 2:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(gLogoTexName, STR_0010AD30, 0, NJD_TEXATTR_GLOBALINDEX);
        break;
    }
    if ((*(s32 (**)(void *))njLoadTextureSlot)(gLogoTexList) == -1) {
        memFree(gLogoTexBuffer);
        IpPanelUpdate();
        syBtExit();
    }
    memFree(gLogoTexBuffer);
    njSetTexture(gLogoTexList);
    njFogDisable();
    FadeStart(-1, 0.0f);
}

void LogoRelease(void) {
    IpPanelUpdate();
    njFadeDisable();
}

/* one frame of the steps above; start skips the hold. Returns -1 when done. */
s32 LogoUpdate(void) {
    s32 fade;
    s32 result;

    gLogoPad = (*(FieldPad *(**)(s32))padGetPeripheralSlot)(0);
    gLogoFading = fade = FadeUpdate();
    if ((gLogoPad->pressed & PAD_START) && gLogoFrames >= 0xF0) {
        gLogoTimer = 0;
        if ((s8)fade == FADE_IN) {
            gLogoFading = 0;
        }
    }
    switch (gLogoStep) {
    case LOGO_START:
        gLogoDrawArg = 0;
        FadeStart(FADE_IN, 0.02f);
        gLogoStep++;
        break;
    case LOGO_FADING_IN:
        if (gLogoFading == 0) {
            gLogoTimer = *(u16 *)&gLogoHoldFrames;
            gLogoStep++;
        }
        break;
    case LOGO_HELD:
        if (--gLogoTimer <= 0) {
            FadeStart(FADE_OUT, 0.02f);
            gLogoStep++;
        }
        break;
    case LOGO_FADING_OUT:
        if (gLogoFading == 0) {
            gLogoStep++;
        }
        break;
    case LOGO_END:
        gLogoStep = LOGO_DONE;
        break;
    }
    LogoDraw(gLogoDrawArg);
    result = 0;
    if (gLogoStep <= LOGO_DONE) {
        result = gLogoStep;
    }
    return result;
}

void LogoDraw(s8 unused) {
    NJS_SPRITE *sprite = &gLogoSprite;

    sprite->p.x = 0.0f;
    sprite->p.y = 0.0f;
    sprite->sx = 1.0f;
    sprite->sy = 1.0f;
    sprite->ang = 0;
    sprite->tlist = (NJS_TEXLIST *)gLogoTexList;
    sprite->tanim = gLogoTexAnim;
    njDrawSprite2D(sprite, 0, -1500.0f, 0x21);
}
