#include "common.h"

typedef struct {
    void *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 *unk1C;
} Info;

extern u8 titleCardTextTexList[];
extern u8 D_0018CDB8[];
extern void TextRenderSjisString(Info *, s32);
extern void TextDrawSjisProportional(void *, void *, s32, s32);

void CardDrawSaveName(u8 *entry) {
    u8 *work = D_0018CDB8;
    Info info = {titleCardTextTexList, 0, 0x200, 0x18, 0, 0, 0x200, entry + 0xC};
    if (*info.unk1C != 0) {
        TextRenderSjisString(&info, 0x20);
    } else {
        TextDrawSjisProportional(work, titleCardTextTexList, 0, 0x200);
    }
}
