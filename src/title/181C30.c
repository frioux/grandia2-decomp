#include "common.h"

typedef struct {
    u8 unk0[0x4C];
    s32 unk4C;
    u8 unk50[0xC];
} Unk00187B28;

typedef struct {
    u8 unk0[8];
    s32 unk8;
    u8 unkC[4];
    u32 pressed;
} Pad;

extern Pad *titlePad;
extern u32 D_00187A90;
extern s32 gTitleCursor;
extern s8 gTitleFading;
extern s32 gTitleResult;
extern s32 D_00187C28;
extern u8 gTitleState;
extern s32 func_00179B70(s16 arg0);
extern Unk00187B28 *CardGetPort(s32 index);
extern void func_0017DE50(s32 player, u32 *mask);
extern s32 FadeBegin(s32 mode);

void TitlePressStartUpdate(void) {
    s32 i;

    if (titlePad->pressed & 8) {
        func_00179B70(2);
        for (i = 0; i < 2; i++) {
            s32 id = CardGetPort(i)->unk4C;

            if ((D_00187A90 & (1 << i)) >> i != id) {
                func_0017DE50(i, &D_00187A90);
                break;
            }
        }
        gTitleState = 1;
        gTitleCursor = 1;
    }
}
