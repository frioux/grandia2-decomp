#include "common.h"
#include "movie_player.h"

/* removes the callbacks and releases the textures */
void MovieShutdownDisplay(void) {
    (*(void (**)(s32))0x100A3C)(0);
    (*(void (**)(s32, s32))0x10032C)(0, 0);
    /* matching quirk: the disc tests which movie this is, then does the same either way */
    if (gMovieTable[gMovieIndex].id == gStaffRollMovie) {
        (*(void (**)(void))0x10065C)();
    } else {
        (*(void (**)(void))0x10065C)();
    }
    (*(void (**)(void))0x100654)();
}
