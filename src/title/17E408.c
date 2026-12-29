#include "common.h"

extern void TitleHeapFree(s32);
extern s32 titleTextWork;
extern s32 gFontGlyphs;
extern s32 gFontCodeTable;
extern s32 gFontMargins;

void TextFree(s32 arg0) {
    if (arg0 != 0) {
        TitleHeapFree(gFontGlyphs);
        TitleHeapFree(gFontCodeTable);
        TitleHeapFree(gFontMargins);
    }
    TitleHeapFree(titleTextWork);
}
