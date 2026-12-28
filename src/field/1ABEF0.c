#include "common.h"

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x1F];
} Skill;

extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern Skill *D_0023A360;
extern s32 D_00238784;
extern s32 D_002387A0[];
extern s32 D_002387DC;
extern s32 D_00238820;
extern s32 D_00238840[];
extern s32 D_002388E0[];
extern u8 D_002397D8[];
extern u8 D_002397E0[];
extern u16 D_002397EC;

void TextDrawSjisProportional(s32 text, u8 *window, s32 line, s32 flags);
void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawEquipment(s32 id, s32 line);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);

void func_001ABEF0(void) {
    s32 id = D_002373A0[D_002372C0[0x12]];
    s32 other = D_002372C0[0x13];
    Skill *skill = D_0023A360;
    s32 i;

    skill += id;

    TextDrawSjisProportional(D_00238784, D_002397D8, 0, 0x80);
    if (D_002397EC == 0x3000) {
        TextDrawSjisProportional(D_002387DC, D_002397D8, 0xB, 0x100);
        return;
    }
    TextDrawSjis(D_00238820, D_002397D8, 0xD, 0x100);
    for (i = 0; i < 10; i++) {
        TextDrawSjisProportional(D_002387A0[i], D_002397D8, i + 1, 0x40);
    }
    if (other == 0) {
        MenuDrawEquipment(id, 0xE);
    } else {
        MenuDrawMemberSets(id, 0xE, skill->unk4C);
    }
    TextDrawSjisProportional(D_002388E0[1], D_002397E0, 0, 0x200);
    TextDrawSjisProportional(D_00238840[0], D_002397D8, 0xB, 0x100);
    TextDrawSjisProportional(D_00238840[1], D_002397D8, 0xC, 0x100);
}
