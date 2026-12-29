#include "common.h"
extern s8 gTitleDebugPrintFlags;
extern s8 gTitleDebugMode;

s32 TitleGetDebugPrintFlags(void) {
    return gTitleDebugPrintFlags;
}

void TitleSetDebugPrintFlags(s8 value) {
    gTitleDebugPrintFlags = value;
}

s8 TitleIsDebugMode(void) {
    return gTitleDebugMode;
}
