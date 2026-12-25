#include "common.h"

extern s32 func_00214B88(f32 *);
extern s32 func_00214D08();
extern s32 func_00214F70();

s32 func_00214A88(f32 *p, f32 t) {
    if (func_00214B88(p) == 0) {
        (*(void (**)(char *, s32, s32, s32, s32))0x103E40)(STR_00245120, p[0], p[1], p[2], t);
    } else {
        (*(void (**)(char *, s32, s32, s32, s32))0x103E40)(STR_00245140, p[0], p[1], p[2], t);
    }
    return 1;
}

s32 func_00214B48(void) {
    return func_00214D08();
}

s32 func_00214B68(void) {
    return func_00214F70();
}
