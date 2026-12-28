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
s32 EvtAreaGetResult(s32 i) {
    EvtArea *o;

    if (i < 0) {
        return 0;
    }
    if (i > D_00238EF8->count) {
        return 0;
    }
    o = &D_00238EF8->areas[i];
    if (!(o->flags & 1)) {
        return o->result & 0xFE;
    }
    return o->result;
}
