#include "common.h"
#include "slots.h"

extern s32 btlMovieErrorCount;
extern char btlMovieErrorText[];

void BtlMovieErrorCallback(s32 arg0, char *message) {
    btlMovieErrorCount++;
    strncpy(btlMovieErrorText, message, 0x100);
}
