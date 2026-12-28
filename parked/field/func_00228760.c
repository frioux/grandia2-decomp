/* score 30 - same size, a few registers or instructions in another order */
#include "common.h"

extern s32 *D_0023B2C0;
extern s32 *D_0023B2C4;
extern s32 D_0023B2C8[2];

void func_00228760(void) {
//{
    s32 *a = D_0023B2C0;
    s32 *b = D_0023B2C4;
    s32 x = D_0023B2C8[0];

    *a = 0;
    D_0023B2C8[1] = x;
    *b = 0;
//|
    s32 *a = D_0023B2C0;
    s32 *p = D_0023B2C8;
    s32 *b = D_0023B2C4;

    *a = 0;
    p[1] = p[0];
    *b = 0;
//|
    s32 *a = D_0023B2C0;
    s32 *b = D_0023B2C4;
    s32 *p = D_0023B2C8;

    *a = 0;
    p[1] = p[0];
    *b = 0;
//|
    s32 *a = D_0023B2C0;
    s32 *p = D_0023B2C8;
    s32 *b = D_0023B2C4;
    s32 x = p[0];

    *a = 0;
    p[1] = x;
    *b = 0;
//}
}
