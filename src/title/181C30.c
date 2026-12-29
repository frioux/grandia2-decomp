#include "common.h"
#include "title_menu.h"

typedef struct {
    u8 unk0[0x4C];
    s32 mounting;
    u8 unk50[0xC];
} CardPort;

extern Pad *D_00187C6C;
extern u32 D_00187A90;
extern s32 D_00187C1C;
extern s8 D_00187C18;
extern s32 D_00187C24;
extern s32 D_00187C28;
extern u8 D_00187C20;
extern s32 func_00179B70(s16 arg0);
extern CardPort *func_00179FA8(s32 index);
extern void func_0017DE50(s32 player, u32 *mask);
extern s32 func_00179CD8(s32 mode);

void func_00181C30(void) {
    s32 i;

    if (D_00187C6C->pressed & 8) {
        func_00179B70(2);
        for (i = 0; i < 2; i++) {
            s32 id = func_00179FA8(i)->mounting;

            if ((D_00187A90 & (1 << i)) >> i != id) {
                func_0017DE50(i, &D_00187A90);
                break;
            }
        }
        D_00187C20 = 1;
        D_00187C1C = 1;
    }
}
