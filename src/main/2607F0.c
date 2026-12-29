#include "common.h"

extern u32 D_002E70D8;
extern s32 *D_00820BA0;
extern s32 D_00820BA4;

s32 func_002607F0(void) {
    return 0x20000 - ((u32) D_002E70D8 >> 4);
}

void func_00260808(void) {
    *D_00820BA0 = D_00820BA4 | 0x51000000;
}

extern u32 *D_00820B80; /* the start of the packet */
extern u32 *gsPacketPtr;
extern u32 *D_00820B90; /* the VIF UNPACK code being written */
extern u32 D_00820B94;  /* quadwords the unpack writes */
extern u32 D_00820B98;  /* the VU memory address it writes to */
extern char D_003FD610[];
extern s32 printf(const char *, ...);
extern void func_00260738(void);

/* close the open VIF UNPACK: fill in its code now that its length is known */
void func_00260828(u32 format) {
    D_002E70D8 += (u8 *)gsPacketPtr - (u8 *)D_00820B90;
    *D_00820B90 = D_00820B98 | (((format | 0x60) << 24) | ((D_00820B94 << 16) | 0x8000));
    D_00820B98 += D_00820B94;
    if (D_00820B98 >= 0x100) {
        printf(D_003FD610);
        for (;;) {
        }
    }
    if (gsPacketPtr - D_00820B80 > 0x32000) {
        func_00260738();
    }
}
