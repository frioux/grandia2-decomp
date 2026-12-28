#include "common.h"

typedef struct UvPart {
    u8 pad0[0x38];
    u16 flags;
    u16 pad3A;
    f32 u;
    f32 v;
} UvPart;

typedef struct OccUv {
    s16 id;
    s16 part;
    s16 last;
    s16 unk6;
    f32 u;
    f32 v;
} OccUv;

void *func_0020DD80(s16);
UvPart *func_0021C850(void *, s32);
UvPart *func_00216C98(void *, s32);
void Node2SetMotionFlagsMove(UvPart *, s32, s32);

void OccUvScrollForward(u8 *arg0) {
    OccUv *a = (OccUv *)(arg0 + 0x20);
    void *m;
    s32 i;
    UvPart *o;

    m = func_0020DD80(((OccUv *)(arg0 + 0x20))->id);
    if (m == 0) {
        return;
    }
    if (a->part == 0 && a->last == 0) {
        o = func_0021C850(m, 0);
        for (i = 0; o != 0;) {
            if (a->u != 0.0f || a->v != 0.0f) {
                Node2SetMotionFlagsMove(o, 0x82, 1);
                o->u = a->u;
                o->v = a->v;
            } else {
                Node2SetMotionFlagsMove(o, 0x80, 0);
                o->u = 0;
                o->v = 0;
                if (!(o->flags >> 2)) {
                    Node2SetMotionFlagsMove(o, 2, 0);
                }
            }
            i++;
            o = func_0021C850(m, i);
        }
    } else {
        for (i = a->part; i <= a->last; i++) {
            o = func_00216C98(m, i);
            if (o != 0) {
                if (a->u != 0.0f || a->v != 0.0f) {
                    Node2SetMotionFlagsMove(o, 0x82, 1);
                    o->u = a->u;
                    o->v = a->v;
                } else {
                    Node2SetMotionFlagsMove(o, 0x80, 0);
                    o->u = 0;
                    o->v = 0;
                    if (!(o->flags >> 2)) {
                        Node2SetMotionFlagsMove(o, 2, 0);
                    }
                }
            }
        }
    }
}
