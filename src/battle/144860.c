#include "common.h"
#include "battle.h"

extern s32 btlReadFile;
extern s32 btlReadBuffer;
extern s32 btlReadRetryWait;

void BtlFileInit(void) {
    btlReadFile = 0;
    btlReadBuffer = 0;
    btlReadRetryWait = 0;
}
