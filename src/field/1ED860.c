#include "common.h"
#pragma nosched

typedef struct GphPart {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 pad30[2];
    u16 drawFlags;
    u8 pad34[2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct GphModel {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 pad2E[4];
    u16 drawFlags;
    void *parts;
    u8 pad38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

struct GphPart *func_00216C98(struct GphModel *, s32);
struct OccCond;
struct OccEntry;
struct GphModel *func_0020DD80(s32);
void OccPartPairBackward(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef s32 IVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

#include "field_occ.h"

void func_001E72D8(GphPart *, s32 *);
void func_001E7090(GphPart *, s32 *);
void func_001E70E0(GphPart *, f32 *);
void func_001E6EB8(GphPart *, f32 *);
void func_001E72F8(GphPart *, f32 *);
void func_001E70B0(GphPart *, f32 *);
void OccPartPairBackward(OccEntry *o) {
    OccPartPair *s = (( OccPartPair *)((u8 *)(o) + 0x20));
    GphPart *nodes[2];
    GphModel *e;
    s32 i;
    s32 j;
    s16 *part;

    part = s->part;
    e = func_0020DD80((( OccPartPair *)((u8 *)(o) + 0x20))->id);
    for (i = 0; i < 2; i++) {
        if (*(s16 *)((i << 1) + (u8 *)part) == 0) {
            nodes[i] = ((void *)0);
        } else {
            nodes[i] = func_00216C98(e, part[i]);
        }
        if (nodes[i] == ((void *)0)) {
            continue;
        }
        if (s->wait[i] > 0) {
            s->wait[i]--;
            continue;
        }
        {
            s16 n = s->count;
            if (s->done[i] >= n) {
                continue;
            }
        }
        if (s->done[i] >= 0) {
            switch (s->mode) {
            case 0: {
                s32 v[4];
                func_001E72D8(nodes[i], v);
                for (j = 0; j < 3; j++) {
                    if (s->step.i[j] != 0) {
                        if (i == 0) {
                            v[j] -= s->step.i[j];
                        } else {
                            v[j] += s->step.i[j];
                        }
                    }
                }
                func_001E7090(nodes[i], v);
                break;
            }
            case 1: {
                f32 v[4];
                func_001E70E0(nodes[i], v);
                for (j = 0; j < 3; j++) {
                    if (s->step.f[j] != 0.0f) {
                        if (i == 0) {
                            v[j] -= s->step.f[j];
                        } else {
                            v[j] += s->step.f[j];
                        }
                    }
                }
                func_001E6EB8(nodes[i], v);
                break;
            }
            case 2: {
                f32 v[4];
                func_001E72F8(nodes[i], v);
                for (j = 0; j < 3; j++) {
                    if (s->step.f[j] != 0.0f) {
                        v[j] -= s->step.f[j];
                    }
                }
                func_001E70B0(nodes[i], v);
                break;
            }
            }
        }
        s->done[i]++;
    }
    if (s->done[0] == s->count && (nodes[1] == ((void *)0) || s->done[1] == s->done[0])) {
        o->timer = 0;
    } else {
        o->timer = s->count;
    }
}
