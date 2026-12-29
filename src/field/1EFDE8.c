#include "common.h"
#include "field_occ.h"

struct GphLight;
struct VuVec3;
struct VuVec4;
struct FldLightRec;
struct OccCond;
struct OccEntry;
struct VuVec3;
struct VuVec4;
struct FldLightRec *FldPointLightGet(s16);
void OccEnd(struct OccEntry *);
void OccLightForwardStart(s16 *);
void OccRotToVecStub(void *, void *);

typedef f32 FVECTOR[3];

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct VuVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} VuVec4;

#include "field_occ.h"

typedef struct GphLight {
    u8 pad0[0x10];
    f32 dir[3];
    f32 range[3];
    f32 color[3];
    u8 pad34[8];
    f32 intensity[2];
} GphLight;
typedef struct {
    VuVec3 pos;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Mark;
extern Mark occLightSaveSlots[];
void OccLightForwardStart(s16 *arg0) {
    OccEntry *obj = (OccEntry *)arg0;
    OccTween *a = (( OccTween *)((u8 *)(obj) + 0x20));
    VuVec4 r;
    GphLight *e;
    Mark *m;

    e = FldPointLightGet(a->id);
    if (e == ((void *)0)) {
        OccEnd(obj);
        return;
    }
    m = ((void *)0);
    if (a->save == 1 && a->id < 16) {
        m = &occLightSaveSlots[a->id];
    }
    obj->timer = a->time;
    switch (a->ease) {
    case 0:
        a->delta.f[0] = a->to.f[0];
        a->delta.f[1] = a->to.f[1];
        a->delta.f[2] = a->to.f[2];
        break;
    case 1 ... 4:
        switch (a->target) {
        case 0:
            a->from[0] = e->color[0];
            a->from[1] = e->color[1];
            a->from[2] = e->color[2];
            if (m != ((void *)0)) {
                m->pos.x = e->color[0];
                m->pos.y = e->color[1];
                m->pos.z = e->color[2];
            }
            break;
        case 1:
            a->from[0] = e->range[0];
            a->from[1] = e->range[1];
            if (m != ((void *)0)) {
                m->unkC = e->range[0];
                m->unk10 = e->range[1];
            }
            break;
        case 2:
            a->from[0] = e->intensity[0];
            a->from[1] = e->intensity[1];
            if (m != ((void *)0)) {
                m->unk14 = e->intensity[0];
                m->unk18 = e->intensity[1];
            }
            break;
        case 3:
            r.x = -e->dir[0];
            r.y = -e->dir[1];
            r.z = -e->dir[2];
            OccRotToVecStub(&r, a->from);
            if (m != ((void *)0)) {
                m->unk1C = a->from[0];
                m->unk20 = a->from[1];
            }
            break;
        }
        if (a->save == 2 && a->id < 16) {
            m = &occLightSaveSlots[a->id];
            switch (a->target) {
            case 0:
                a->to.f[0] = m->pos.x;
                a->to.f[1] = m->pos.y;
                a->to.f[2] = m->pos.z;
                break;
            case 1:
                a->to.f[0] = m->unkC;
                a->to.f[1] = m->unk10;
                a->to.f[2] = 0.0f;
                break;
            case 2:
                a->to.f[0] = m->unk14;
                a->to.f[1] = m->unk18;
                a->to.f[2] = 0.0f;
                break;
            case 3:
                a->to.f[0] = m->unk1C;
                a->to.f[1] = m->unk20;
                a->to.f[2] = 0.0f;
                break;
            }
        }
        a->delta.f[0] = a->to.f[0] - a->from[0];
        a->count = 0;
        a->delta.f[1] = a->to.f[1] - a->from[1];
        a->delta.f[2] = a->to.f[2] - a->from[2];
        break;
    }
}
