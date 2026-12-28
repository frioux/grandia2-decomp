#include "common.h"

extern s32 D_00420B04;
extern volatile s32 D_00420B10[];
extern s32 D_00820B9C;

void func_00260E78(void) {
    if ((D_00420B04 != (-1)) && (D_00420B10[D_00420B04] == 2)) {
        D_00420B10[D_00420B04] = 3;
        D_00820B9C = -1;
        D_00420B10[D_00420B04] = 4;
        do { D_00420B04 = -1; } while (0); /* a plain store gets the registers the other way round */
    }
}

extern volatile s32 D_00420B00;
extern s32 D_00420B08;
extern u8 D_002AB920[];
extern void func_00260F60(s32);
extern s32 func_00260F98(s32, s32);
extern void func_00261020(s32, u8 *);
extern s32 func_00260340(s32);
extern void AddDmacHandler();
extern void func_002A5620(s32);

void func_00260EC8(void) {
    func_00260F60(1);
    func_00260F98(1, 1);
    func_00261020(1, D_002AB920);
    func_00260F98(1, 1);
    D_00420B10[1] = 0;
    D_00420B10[0] = D_00420B10[1];
    D_00420B04 = -1;
    D_00820B9C = -1;
    D_00420B08 = -1;
    D_00420B00 = 0;
    AddDmacHandler(1, func_00260340, 0);
    func_002A5620(1);
}
