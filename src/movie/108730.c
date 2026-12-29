#include "common.h"
#include "slots.h"

extern s32 gMovieErrorCount;
extern char gMovieErrorMessage[];

void MovieErrorCallback(s32 arg0, char *message) {
    gMovieErrorCount++;
    strncpy(gMovieErrorMessage, message, 0x100);
}
