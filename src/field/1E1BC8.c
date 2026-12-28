#include "common.h"

typedef struct EvtArea {
    s16 unk0;
    s16 id;
    s8 state;
    s8 target;
    s8 shape;
    u8 flags;
    s8 mode;
    u8 chk;
    s8 unkA;
    s8 result;
    void *link;
    u16 start;
    s16 count;
    f32 pos[3];
    f32 move[3];
    f32 ofs[3];
    f32 scale[3];
    s32 rot[3];
    f32 radius;
    union {
        f32 box[7];
        struct {
            f32 a[3];
            f32 b[3];
        } capsule;
        struct {
            f32 ofs[3];
            f32 radius;
            f32 height;
        } cylinder;
    } shapeData;
} EvtArea;

typedef struct EvtAreaTable {
    s32 count;
    EvtArea *areas;
} EvtAreaTable;
extern EvtAreaTable *D_00238EF8;
static inline void vset(f32 *d, f32 x, f32 y, f32 z) {
    d[0] = x;
    d[1] = y;
    d[2] = z;
}
void EvtAreaSetDefault(s32 arg0, EvtArea *arg1) {
    EvtArea *o = &D_00238EF8->areas[arg0];

    o->state = 1;
    o->id = 0;
    o->shape = 0;
    o->mode = 0;
    o->unkA = 2;
    o->ofs[1] = 50.0f;
    o->link = ((void *)0);
    o->chk = 0;
    o->ofs[0] = 100.0f;
    o->ofs[2] = 100.0f;
    o->radius = 86.6025f;
    vset(arg1->shapeData.box, 100.0f, 100.0f, 100.0f);
    arg1->result = 0;
}
