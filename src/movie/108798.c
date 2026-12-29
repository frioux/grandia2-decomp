#include "common.h"

extern s32 gMovieVsyncCount;

void MovieVsyncCallback(void) {
    gMovieVsyncCount += 1;
}
