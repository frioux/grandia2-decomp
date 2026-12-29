#include "common.h"

typedef struct  {
    u8 pad0[0x210];
    s32 unk210;
} Unk00161804;
extern s32 btlStartMode;
extern Unk00161804 *btlHandoff;
extern s32 ArchiveRead(s32, s32, s32);
extern u32 btlFontData;
extern u32 btlFontSpans;

void TextFontLoad(void) {
    if (btlStartMode == 0) {
        btlFontData = ArchiveRead(2, 3, 0);
        if (btlFontData == 0) {
            return;
        }
    } else {
        btlFontData = btlHandoff->unk210;
    }
    btlFontSpans = ArchiveRead(2, 4, 0);
}
