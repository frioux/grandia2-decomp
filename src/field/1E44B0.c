#include "common.h"

typedef struct GphPart {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
} GphPart;

typedef struct GphModel {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
} GphModel;

struct GphPart *func_00216C98(struct GphModel *, s32);
struct OccCond;
struct OccEntry;
struct GphModel *func_0020DD80(s32);
void OccRotateBegin(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef s32 IVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

#include "field_occ.h"

void OccRotateBegin(OccEntry *obj) {
    OccTween *s = &obj->params.tween;
    GphModel *e;
    GphPart *part;
    GphModel *e2;
    s32 i;

    if (s->target == 0) {
        if (obj->flags & 0x100) {
            e = func_0020DD80(s->id);
            if (e != ((void *)0)) {
                for (i = s->part; i <= s->last; i++) {
                    part = func_00216C98(e, i);
                    if (part != ((void *)0)) {
                        part->flags &= ~2;
                    }
                }
            }
        } else {
            for (i = 0; i < s->last + 1; i++) {
                e2 = func_0020DD80(s->id + i);
                if (e2 != ((void *)0)) {
                    e2->flags &= ~2;
                }
            }
        }
    }
}
