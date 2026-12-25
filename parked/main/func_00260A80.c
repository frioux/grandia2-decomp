#include "common.h"

extern u32 *D_00820B80;
extern u8 *D_00820BA8;
extern s32 D_00420B00;
extern u8 D_00420B80[][0x200000];
extern char D_003FD628[];
extern s32 printf(const char *, ...);
extern void func_00260428(void);

void func_00260A80(void) {
    func_00260428();
    *D_00820B80 |= ((D_00820BA8 - (u8 *)D_00820B80) >> 4) - 1;
    if ((D_00820BA8 - D_00420B80[D_00420B00]) >> 2 > 0x80000) {
        printf(D_003FD628, D_00820BA8);
        for (;;) {
        }
    }
    D_00820B80 = (u32 *)D_00820BA8;
}

