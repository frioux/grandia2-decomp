/* Parked: score 1080. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct  {
    void *work;
    s32 type;
    Vec3 pos;
    s32 unk14;
    void (*update)(void);
    void (*draw)(void);
} Unk16D4E8;
extern Unk16D4E8 D_0016D4E8[];
extern void *func_0010F410(s32);
extern void func_00120A80(void);
extern void SparkDraw(void);
extern void func_00120EC8(void);
extern void func_00121260(void);

void func_001205C0(s32 type, Vec3 *pos, s32 arg2) {
    Unk16D4E8 *e;
    s32 i;
    s32 *work;
    for (i = 0; i < 0x10; i++) {
        if (D_0016D4E8[i].work == ((void *) 0)) {
            do {
            }
            while (0);
            break;
        }
    }
    do {
        e = (i < 0x10) ? (&D_0016D4E8[i]) : ((void *) 0);
    }
    while (0);
    if (e == ((void *) 0)) {
        return;
    }
    e->type = type;
    e->pos = *pos;
    e->unk14 = arg2;
    if (type <= 0) {
        return;
    }
    if (type >= 7)
        if (type == 8) {
        work = func_0010F410(0x104);
        e->update = func_00120EC8;
        e->draw = func_00121260;
    } else {
        return;
    } else {
        work = func_0010F410(0x274);
        e->update = func_00120A80;
        e->draw = SparkDraw;
    }
    *work = 0;
    e->work = work;
}
