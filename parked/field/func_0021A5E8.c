/* score 710 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    u16 *type;
    u8 pad4[4];
    f32 at[3];
    f32 extra;
} S21A5E8;
extern s8 D_0023AF11;
extern u8 D_0023AF13;
extern s8 D_0023AF14;
extern s8 D_0023AF17;
extern s8 D_0023AF18;
extern s8 D_0023AF19;
extern s16 D_0023AF1C;
extern s16 D_0023AF1E;
extern s16 D_0023AF20;
extern f32 D_0023AF38;
extern s32 D_0023AF5C;
extern f32 D_0023AF6C;
extern f32 D_0023AF70;
extern f32 D_0023AF74;
extern f32 D_0023AF78;
extern s32 D_0023AFE8;
extern void (*D_00239E60)(S21A5E8 *);
extern void (*D_00239E68[])(S21A5E8 *);
extern void func_0021A940(S21A5E8 *, s32);
extern void func_0021A890(S21A5E8 *, s32);
extern s32 func_00219428(f32 *, f32);
extern void func_00219A90(s32, s32);

unsigned int func_0021A5E8(S21A5E8 *obj) {
    f32 new_var;
    s32 type;
    int keep;
    type = (obj->type != 0) ? (*obj->type) : (0);
    D_0023AF18 = D_0023AF13;
    D_0023AF1E = (D_0023AFE8 = (keep = (D_0023AF20 = 0)));
    if (D_0023AF11 == 0) {
        do {
            if (D_0023AF18 != 3) {
                D_0023AFE8 = 1;
                D_0023AF19 = 0;
                if (D_0023AF5C != 0) {
                    D_0023AF19 = 1;
                }
                keep = 0x2A;
                if (type == keep) {
                    D_0023AF19 = 4;
                    keep = 1;
                    D_0023AF18 = 2;
                    (*((void (**)(s32)) 0x103358))(1);
                }
            } else {
                D_0023AF19 = 0;
            }
        }
        while (0);
    } else {
        (*((void (**)(f32, f32)) 0x1004E0))(0.0f, D_0023AF6C + D_0023AF38);
        new_var = D_0023AF70;
        (*((void (**)(f32, f32, f32)) 0x1004DC))(new_var, D_0023AF74, D_0023AF78);
        D_0023AF1C = 0;
        D_0023AF19 = 0;
    }
    do {
        if (D_0023AF1C & 2) {
            func_0021A940(obj, keep);
        }
    }
    while (0);
    if (D_0023AFE8 != 0) {
        if (D_0023AF18 != 0) {
            D_0023AF14 = func_00219428(obj->at, obj->extra);
            func_00219A90(D_0023AF19, D_0023AF18);
            D_0023AF17 = 1;
        } else
            if (D_0023AF17 != 0) {
            func_00219A90(D_0023AF19, 0);
            D_0023AF17 = 0;
        }
        if (D_0023AF5C != 0) {
            D_0023AF19 |= 1;
        } else {
            D_0023AF19 &= 0xFE;
        }
    }
    D_00239E60 = D_00239E68[D_0023AF19];
    D_00239E68[D_0023AF19](obj);
    if (D_0023AFE8 == 0) {
        D_0023AF17 = 1;
    }
    do {
        if (D_0023AF1E != 0) {
            D_0023AF17 = 1;
        }
    }
    while (0);
    if (D_0023AF1C & 2) {
        func_0021A890(obj, keep);
    }
}
