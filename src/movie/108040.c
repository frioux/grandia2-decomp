#include "common.h"
#include "movie_player.h"

extern u16 gMovieKeepDisplay;
extern s32 gMovieResult;
extern s32 gMovieShowInfo;
extern s32 D_0010CBA0[];
extern s32 D_0010CBB8[];
extern s32 *D_0010BC84;
extern u8 gMovieTexInfo[];
extern u8 gMovieTexMemList[];
extern u8 gMovieTexNames[];
extern void *gMovieTexBuffer;
extern s32 gMovieTexLoadResult;
extern u16 gMovieBlankTexture[];
extern void __main(void);
extern void MovieInitDisplay(void);
extern void MovieInitLibrary(void);
extern void MovieShutdownDisplay(void);
extern s32 MovieUpdate(void);

/* plays the movie whose number is in the low bits of arg0; bit 15 keeps the display */
s32 MovieMain(s32 arg0) {
    s32 i;
    __main();
    (*(void  (**)(char *))0x103E40)(STR_0010C810);
    gMovieShowInfo = 0;
    gMovieIndex = arg0 & 0x7FFF;
    gMovieKeepDisplay = arg0 & 0x8000;
    for (i = 0; i < 128; i++) {
        if (gMovieTable[i].id == gMovieIndex) {
            gMovieIndex = i;
            break;
        }
    }
    if (i == 128) {
        return gMovieKeepDisplay != 0 ? 0 : 3;
    }
    for (i = 0; i < 128; i++) {
        gMovieBlankTexture[i] = 0;
    }
    if (gMovieTable[gMovieIndex].inBtlDir == 0) {
        (*(void  (**)(char *))0x100300)(STR_0010C820);
    } else {
        (*(void  (**)(char *))0x100300)(STR_0010C828);
    }
    if (gMovieKeepDisplay == 0) {
        MovieInitDisplay();
    }
    MovieInitLibrary();
    if (**(s32 **)0x104018 != 0) {
        gStaffRollMovie = 2;
    } else {
        gStaffRollMovie = 0xB;
    }
    if (gMovieTable[gMovieIndex].id == gStaffRollMovie) {
        gMovieTexBuffer = (*(void *(**)(s32))0x1017A8)(0x100800);
        if (gMovieTexBuffer != NULL) {
            if (gMovieKeepDisplay == 0) {
                (*(void  (**)(void *, s32))0x100720)(gMovieTexMemList, 0x10);
                (*(void  (**)(void *, s32))0x100724)(gMovieTexBuffer, 0x100800);
            }
            (*(void  (**)(void *, void *, s32, s32, s32))0x100A18)(gMovieTexInfo, gMovieBlankTexture, 0x101, 8, 8);
            (*(void  (**)(void *, void *, s32, s32))0x100A20)(gMovieTexNames, gMovieTexInfo, 0, 0x40800000);
            (*(void  (**)(void *, char *, s32, s32))0x100A20)(gMovieTexNames + 0xC, STR_0010C830, 1, 0x800000);
            gMovieTexLoadResult = (*(s32  (**)(void *))0x10077C)(gMovieTexList);
            if (gMovieTexLoadResult == (-1)) {
                (*(void  (**)(void *))0x101798)(gMovieTexBuffer);
                (*(void  (**)(void))0x101708)();
            }
            (*(void  (**)(void *))0x100A14)(gMovieTexList);
        } else {
            (*(void  (**)(void))0x101708)();
        }
    } else {
        gMovieTexBuffer = (*(void *(**)(s32))0x1017A8)(0x1000);
        if (gMovieTexBuffer != NULL) {
            if (gMovieKeepDisplay == 0) {
                (*(void  (**)(void *, s32))0x100720)(gMovieTexMemList, 0x10);
                (*(void  (**)(void *, s32))0x100724)(gMovieTexBuffer, 0x1000);
            }
            (*(void  (**)(void *, void *, s32, s32, s32))0x100A18)(gMovieTexInfo, gMovieBlankTexture, 0x101, 8, 8);
            (*(void  (**)(void *, void *, s32, s32))0x100A20)(gMovieTexNames, gMovieTexInfo, 0, 0x40800000);
            (*(void  (**)(void *, void *, s32, s32))0x100A20)(gMovieTexNames + 0xC, gMovieTexInfo, 1, 0x40800000);
            gMovieTexLoadResult = (*(s32  (**)(void *))0x10077C)(gMovieTexList);
            if (gMovieTexLoadResult == (-1)) {
                (*(void  (**)(void *))0x101798)(gMovieTexBuffer);
                (*(void  (**)(void))0x101708)();
            }
            (*(void  (**)(void *))0x100A14)(gMovieTexList);
        } else {
            (*(void  (**)(void))0x101708)();
        }
    }
    if (gMovieTable[gMovieIndex].monoFormat == 0) {
        for (i = 0; i < 6; i++) {
            D_0010CBA0[i] = D_0010BC84[i];
        }
        for (i = 0; i < 6; i++) {
            D_0010BC84[i] = 0;
        }
        for (i = 0; i < 6; i++) {
            D_0010CBB8[i] = D_0010BC84[i];
        }
    }
    for (;;) {
        (*(void  (**)(void))0x102230)();
        if (MovieUpdate() < 0) {
            break;
        }
        (*(void  (**)(void))0x103E04)();
        (*(void  (**)(void))0x100AB0)();
    }
    (*(void  (**)(void))0x100AB0)();
    if (gMoviePlayer != NULL) {
        gMoviePlayer->vtbl->stop(gMoviePlayer);
        gMoviePlayer->vtbl->destroy(gMoviePlayer);
        (*(void  (**)(void *))0x101798)(gMoviePlayerParams.work);
        gMoviePlayer = (void *) 0;
        (*(void  (**)(void))0x10152C)();
        (*(void  (**)(void))0x103E04)();
        (*(void  (**)(void))0x100AB0)();
    }
    ((volatile s32 *) D_0010BC84)[0] = 0xF1F;
    ((volatile s32 *) D_0010BC84)[5] = 0xF0F;
    ((volatile s32 *) D_0010BC84)[4] = 0xF1F;
    ((volatile s32 *) D_0010BC84)[1] = 0xF0F;
    ((volatile s32 *) D_0010BC84)[2] = 0xF1F;
    ((volatile s32 *) D_0010BC84)[3] = 0xF0F;
    /* matching quirk: this slot read through an s32 */
    ((void (*)(void)) (*((s32 *) 0x101538)))();
    if (gMovieTable[gMovieIndex].id == gStaffRollMovie) {
        (*(void  (**)(void *))0x101798)(gMovieTexBuffer);
        (*(s32  (**)(void *))0x1008AC)(gMovieTexList);
    } else {
        (*(void  (**)(void *))0x101798)(gMovieTexBuffer);
        (*(s32  (**)(void *))0x1008AC)(gMovieTexList);
    }
    if (gMovieKeepDisplay == 0) {
        MovieShutdownDisplay();
    }
    (*(void  (**)(void))0x100AB0)();
    if (gMovieKeepDisplay != 0) {
        gMovieResult = (u8) gMovieResult;
        if (gMovieResult == 3) {
            gMovieResult = 0x20000;
        }
    } else {
        gMovieResult = (gMovieResult >> 8) & 0xFF;
        if (arg0 == 1) {
            gMovieResult = 0x4B0003;
        }
    }
    if (gMovieResult == 0xFF) {
        gMovieResult = -1;
    }
    return gMovieResult;
}
