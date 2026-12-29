#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 id;
    u8 pad9[0x14 - 9];
} Movie;

extern Movie gMovieTable[];
extern s32 gMovieIndex;
extern u8 gStaffRollMovie;

void MovieShutdownDisplay(void) {
    (*(void (**)(s32))0x100A3C)(0);
    (*(void (**)(s32, s32))0x10032C)(0, 0);
    if (gMovieTable[gMovieIndex].id == gStaffRollMovie) {
        (*(void (**)(void))0x10065C)();
    } else {
        (*(void (**)(void))0x10065C)();
    }
    (*(void (**)(void))0x100654)();
}
