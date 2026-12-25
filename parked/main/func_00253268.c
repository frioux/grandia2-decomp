/* score 1295, 36 rows differ: 264 bytes against the disc's 268. */
#include "common.h"

extern s32 func_002528F0(void);
extern s32 func_00297620(s32, s32, void *, s32);
extern void func_00297B08(s32, void *, void *);
extern s32 func_002978F0(s32, void *, s32);
extern s32 func_00297740(s32);
extern void *D_0040A290;
extern s32 D_0040A288, D_0040A28C;

s32 func_00253268(void *a, void *b, void *dst, s32 sectors) {
    s32 status[2];
    s32 fd = func_002528F0();
    s32 h;
    s32 size;

    while (func_00297620(fd, 0, b, 1) != 0) {
        func_00297B08(0, &status[0], &status[1]);
    }
    func_00297B08(0, &status[0], &status[1]);
    if (status[0] == 2) {
        h = status[1];
        size = sectors << 9;
        if (func_002978F0(h, dst, size) != 0) {
            if (func_00297740(h) == 0) {
                func_00297B08(0, &status[0], &status[1]);
            }
        } else {
            D_0040A290 = a;
            D_0040A288 = h;
            D_0040A28C = size;
            return 0;
        }
    }
    return -1;
}

