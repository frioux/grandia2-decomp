/* score 1302 with the globals volatile, as the interrupt handlers that share them would have them. */
#include "common.h"

extern u32 *D_00820B80, *D_00820BA8;
extern volatile s32 D_00420B00;
extern volatile s32 D_00420B10[];
extern volatile u8 D_00420B80[][0x200000];
extern volatile s32 D_002E70D8;
extern void func_002A54E8(s32);
extern void func_002A5550(void);

void func_002608F8(void) {
    for (;;) {
        if (D_00420B10[D_00420B00] == 0 || D_00420B10[D_00420B00] == 4) {
            func_002A54E8(2);
            D_00420B10[D_00420B00] = 1;
            D_00820BA8 = D_00820B80 = (u32 *)D_00420B80[D_00420B00];
            func_002A5550();
            break;
        }
        if (D_00420B10[D_00420B00] == 1) {
            D_00820BA8 = D_00820B80;
            break;
        }
    }
    D_002E70D8 = 0;
}

