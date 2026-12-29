/* score 730, 31 rows differ: same size, different instructions. */
#include "common.h"

extern u32 *D_00820B80;
extern u32 *gsPacketPtr;
extern u32 *D_00820B90;
extern s32 D_00820B94;
extern s32 D_00820B98;
extern s32 D_002E70D8;
extern char D_003FD610[];
extern s32 printf(const char *, ...);
extern void func_00260738(void);

void func_00260828(s32 reg) {
    D_002E70D8 += ((s16) gsPacketPtr) - ((s32) D_00820B90);
    *D_00820B90 = (D_00820B98 | ((reg | 0x60) << 24)) | ((D_00820B94 << 16) | 0x8000);
    do {
        D_00820B98 += D_00820B94;
    }
    while (0);
    if (D_00820B98 >= 0x100u) {
        printf(D_003FD610);
        for (;;) {
        }
    }
    if ((gsPacketPtr - D_00820B80) > 0x32000) {
        func_00260738();
    }
}
