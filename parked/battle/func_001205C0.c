/* Parked: score 20. The disc clears the work's first word before storing its address. */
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
extern Unk16D4E8 btlSparks[];
extern void *func_0010F410(s32);
extern void func_00120A80(void);
extern void SparkDraw(void);
extern void func_00120EC8(void);
extern void func_00121260(void);

void func_001205C0(s32 type, Vec3 *pos, s32 arg2) {
    Unk16D4E8 *e = btlSparks;
    s32 i;
    s32 *work;

    for (i = 0; i < 0x10; i++, e++) {
        if (e->work == NULL) {
            break;
        }
    }
    if (i >= 0x10) {
        return;
    }
    e->type = type;
    e->pos = *pos;
    e->unk14 = arg2;
    switch (type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        work = func_0010F410(0x104);
        e->update = func_00120A80;
        e->draw = SparkDraw;
        break;
    case 8:
        work = func_0010F410(0x274);
        e->update = func_00120EC8;
        e->draw = func_00121260;
        break;
    default:
        return;
    }
    e->work = work;
    *work = 0;
}
