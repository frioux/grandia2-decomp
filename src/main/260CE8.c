#include "common.h"

extern s32 D_00820B88;
extern s32 D_00820B8C;

s32 func_00260CE8(void) {
    return D_00820B88 - D_00820B8C;
}

extern void DisableIntc(s32);
extern void EnableIntc(s32);
extern void InvalidDCache(void *, void *);
extern void func_00260F98(s32, s32);
extern void func_00261020(s32, void *);
extern s32 D_00420B04;
extern s32 D_00420B08;
extern volatile s32 D_00420B10[];
extern u8 D_00420B80[][0x200000];
extern s32 D_00820B9C;
extern u8 D_00820B7C[];

s32 func_00260D00(void) {
    s32 n;

    if (D_00420B04 == -1 && D_00420B08 == D_00420B04) {
        return;
    }
    n = D_00420B04 == -1 ? D_00420B08 : D_00420B04;
    if (D_00420B10[n] != 2 && D_00420B10[n] != 4) {
        return;
    }
    while (D_00820B9C != -1) {
        func_00260F98(1, 1);
    }
    DisableIntc(2);
    D_00820B9C = n;
    D_00420B10[n] = 3;
    if (D_00420B04 != -1) {
        D_00420B04 = -1;
    } else {
        D_00420B08 = D_00420B04;
    }
    *(volatile s32 *)0x10000800 = 0;
    InvalidDCache(D_00420B80[D_00820B9C], D_00820B7C);
    func_00261020(1, D_00420B80[D_00820B9C]);
    EnableIntc(2);
    return D_00820B9C;
}
