#include "common.h"

extern u32 *D_00820B80;
extern u8 *gsPacketPtr;
extern s32 D_00420B00;
extern u8 D_00420B80[][0x200000];
extern char D_003FD628[];
extern s32 printf(const char *, ...);
extern void func_00260428(void);

void func_00260A80(void) {
    u8 *end;
    u32 *tag;
    s32 n;

    func_00260428();
    tag = D_00820B80;
    end = gsPacketPtr;
    n = (s32)(end - (u8 *)D_00420B80 - D_00420B00 * 0x200000) >> 2;
    *tag |= ((end - (u8 *)tag) >> 4) - 1;
    if (n > 0x80000) {
        printf(D_003FD628, end);
        for (;;) {
        }
    }
    D_00820B80 = (u32 *)gsPacketPtr;
}
