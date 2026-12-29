#include "common.h"

extern s32 gMovieErrorCount;
extern char gMovieErrorMessage[];

void MovieErrorCallback(s32 arg0, char *message) {
    gMovieErrorCount++;
    (*(s32 (**)(char *, char *, s32))0x1019B4)(gMovieErrorMessage, message, 0x100);
}
