/* Parked: score 410. Registers and the order of the struct stores differ. */
#include "common.h"

typedef struct  {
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
extern void TextRenderSjisString();
extern void TextDrawSjisProportional();

void CardDrawSaveName(u8 *entry) {
    Info info = {titleCardTextTexList, 0, 0x200, 0x18, 0, 0, 0x200, entry + 0xC};
    if ((*info.unk1C) != 0) {
        TextRenderSjisString(&info, 0x20, entry);
    } else {
        TextDrawSjisProportional(D_0018CDB8, titleCardTextTexList, 0, 0x200, entry);
    }
}
