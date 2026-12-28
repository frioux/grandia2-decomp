#include "common.h"

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x1F];
} Skill;

extern s32 gMenuState[];
extern s32 D_002373A0[];
extern Skill *gMembers;
extern s32 D_00238784;
extern s32 D_002387A0[];
extern s32 D_002387DC;
extern s32 D_00238820;
extern s32 D_00238840[];
extern s32 D_002388E0[];
extern u8 gMenuTextTexList[];
extern u8 gMenuHeadingTexList[];
extern u16 gMenuPage;

void func_0019FA00(s32 text, u8 *window, s32 line, s32 flags);
void func_0019F878(s32 text, u8 *window, s32 line, s32 flags);
void func_001A5040(s32 id, s32 line);
void func_001A5780(s32 id, s32 line, s32 kind);

void func_001ABEF0(void) {
    s32 id = D_002373A0[gMenuState[0x12]];
    s32 other = gMenuState[0x13];
    Skill *skill = gMembers;
    s32 i;

    skill += id;

    func_0019FA00(D_00238784, gMenuTextTexList, 0, 0x80);
    if (gMenuPage == 0x3000) {
        func_0019FA00(D_002387DC, gMenuTextTexList, 0xB, 0x100);
        return;
    }
    func_0019F878(D_00238820, gMenuTextTexList, 0xD, 0x100);
    for (i = 0; i < 10; i++) {
        func_0019FA00(D_002387A0[i], gMenuTextTexList, i + 1, 0x40);
    }
    if (other == 0) {
        func_001A5040(id, 0xE);
    } else {
        func_001A5780(id, 0xE, skill->unk4C);
    }
    func_0019FA00(D_002388E0[1], gMenuHeadingTexList, 0, 0x200);
    func_0019FA00(D_00238840[0], gMenuTextTexList, 0xB, 0x100);
    func_0019FA00(D_00238840[1], gMenuTextTexList, 0xC, 0x100);
}
