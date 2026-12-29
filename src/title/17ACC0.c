#include "common.h"

typedef struct {
    void *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Info;

extern u8 titleCardTextTexList[];
extern u8 *D_0018C81C;
extern u8 *D_0018C820;
extern u8 *D_0018C824;
extern u8 *D_0018C830;
extern void CardDrawMessage(u8 *text);

void CardShowMessage(s32 kind) {
    Info info;

    info.unk0 = titleCardTextTexList;
    info.unk4 = 4;
    info.unk8 = 0x200;
    info.unkC = 0x18;
    info.unk10 = 0;
    info.unk14 = 0;
    info.unk18 = 0x200;

    switch (kind) {
    case 0:
        CardDrawMessage(D_0018C81C);
        break;
    case 1:
        CardDrawMessage(D_0018C820);
        break;
    case 2:
        CardDrawMessage(D_0018C824);
        break;
    case 3:
        CardDrawMessage(D_0018C830);
        break;
    }
}
