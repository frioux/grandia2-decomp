#include "common.h"
#include "slots.h"

typedef struct {
    u16 *type;
    s32 unk4;
    f32 position[3];
    f32 radius;
} DrawObject;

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
extern void *D_0023AF5C;
extern f32 D_0023AF6C;
extern f32 D_0023AF70;
extern f32 D_0023AF74;
extern f32 D_0023AF78;
extern s32 D_0023AFE8;
extern void (*D_00239E60)(DrawObject *);
extern void (*D_00239E68[])(DrawObject *);
extern void func_0021A940(DrawObject *, s32);
extern s32 func_0021A890(DrawObject *, s32);
extern s32 func_00219428(f32 *, f32);
extern void func_00219A90(s32, s32);

void func_0021A5E8(DrawObject *obj) {
    s32 type;
    s32 keep;

    type = (obj->type != NULL) ? *obj->type : 0;
    do { /* matching quirk */
        D_0023AF18 = D_0023AF13;
        keep = 0;
        D_0023AFE8 = 0;
        D_0023AF1E = 0;
        D_0023AF20 = 0;
        if (D_0023AF11 == 0) {
            if (D_0023AF18 == 3) {
                D_0023AF19 = 0;
                goto out;
            }
            D_0023AFE8 = 1;
            D_0023AF19 = 0;
            if (D_0023AF5C != NULL) {
                D_0023AF19 = 1;
            }
            if (type == 0x2A) {
                D_0023AF19 = 4;
                D_0023AF18 = 2;
                keep = 1;
                func_0025DD50(1);
            }
        } else {
            njCnkSetEasyLightIntensity(0.0f, D_0023AF6C + D_0023AF38);
            njCnkSetEasyLightColor(D_0023AF70, D_0023AF74, D_0023AF78);
            D_0023AF1C = 0;
            D_0023AF19 = 0;
        }
    } while (0);
out:
    if (D_0023AF1C & 2) {
        func_0021A940(obj, keep);
    }
    do { /* matching quirk */
        if (D_0023AFE8 != 0) {
            if (D_0023AF18 != 0) {
                D_0023AF14 = func_00219428(obj->position, obj->radius);
                func_00219A90(D_0023AF19, D_0023AF18);
                D_0023AF17 = 1;
            } else if (D_0023AF17 != 0) {
                func_00219A90(D_0023AF19, 0);
                D_0023AF17 = 0;
            }
            if (D_0023AF5C != NULL) {
                D_0023AF19 |= 1;
            } else {
                D_0023AF19 &= 0xFE;
            }
        }
        D_00239E60 = D_00239E68[D_0023AF19];
        D_00239E60(obj);
    } while (0);
    if (D_0023AFE8 == 0) {
        D_0023AF17 = 1;
    }

    if (D_0023AF1E != 0) {
        D_0023AF17 = 1;
    }

    if (D_0023AF1C & 2) {
        func_0021A890(obj, keep);
    }
}
