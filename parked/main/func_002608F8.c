/* score 532: the disc saves one register fewer (it does not hoist the store's address). */
#include "common.h"

extern u32 *D_00820B80;
extern u32 *gsPacketPtr;
extern volatile s32 D_00420B00;
extern volatile s32 D_00420B10[];
extern volatile u8 D_00420B80[][0x200000];
extern volatile s32 D_002E70D8;
extern void func_002A54E8(s32);
extern void func_002A5550(void);

s32 func_002608F8(void) {
    while (1) {
        if ((D_00420B10[D_00420B00] == 0) || (D_00420B10[D_00420B00] == 4)) {
            func_002A54E8(2);
            D_00420B10[D_00420B00] = 1;
            D_00820B80 = (u32 *) D_00420B80[D_00420B00];
            gsPacketPtr = D_00820B80;
            func_002A5550();
            break;
        }
        if (D_00420B10[D_00420B00] == 1) {
            gsPacketPtr = D_00820B80;
            break;
        }
    }
    {
        s32 n = D_00420B00;
        D_002E70D8 = 0;
        return n;
    }
}
