#include "common.h"

extern void EndingHeapFree(s32);
extern s32 gTextWork;
extern s32 gFontGlyphs;
extern s32 gFontCodeTable;
extern s32 gFontMargins;

void TextFree(s32 arg0) {
    if (arg0 != 0) {
        EndingHeapFree(gFontGlyphs);
        EndingHeapFree(gFontCodeTable);
        EndingHeapFree(gFontMargins);
    }
    EndingHeapFree(gTextWork);
}
