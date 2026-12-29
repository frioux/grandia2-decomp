/*
 * The map's objects: their models, textures, motions and drawing.
 */

#include "common.h"
#include "field_parts.h"
#include "field_mdlpool.h"
#include "field_msg.h"
#include "slots.h"

typedef struct S20DF80Node {
    u8 pad0[8];
    s32 unk8;
    u8 pad[0x24];
    struct S20DF80Extra *unk30;
    struct S20DF80Node *next;
} S20DF80Node;

typedef struct S20DF80Extra {
    s16 type;
    s16 unk2;
    u8 pad4[4];
    struct S20DF80Extra *unk8;
    u8 unkC[0xC];
    u8 unk18[1];
} S20DF80Extra;

typedef struct {
    u8 pad0[0x30];
    S20DF80Node *head;
} S20DF80List;

typedef struct {
    u8 pad0[0x2C];
    S20DF80List *list;
} S20DF80;

/* the map's object models */
typedef struct {
    s32 count;
    PoolModel *items[0x40];
} FldObjList;

extern void MdlPoolSelect(MdlPool *pool);
extern s32 MdlPoolLayout();
extern FldObjList *fldModelTable;
extern MdlPool gFldModelPool;
extern FldObjList gFldObjList;
extern s32 MdlPoolReset();
extern s32 MdlPoolClear();
extern void *MdlPoolGetModel(s32);
extern void ChrModelDraw(void *);
extern u8 gDebugDispFlags;
extern void ChrMotUpdate(void *);
extern S20DF80Extra *MdlPoolAllocPart(void);
extern void ModelCalcBounds(S20DF80Extra *, u8 *, u8 *);

void FldObjFreeTextures(void);
void FldObjSetupNodes(S20DF80 *arg0);

s32 FldObjTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirFldObj(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirFldObj(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirFldObj(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirFldObj(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirFldObj(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirFldObj(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointFldObj(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointFldObj(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWFldObj(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleFldObj(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidFldObj(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddFldObj(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubFldObj(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulFldObj(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3FldObj(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyFldObj(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterFldObj(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeFldObj(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossFldObj(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotFldObj(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisFldObj(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

u32 *FldObjInit(u32 *memory) {
    fldModelTable = &gFldObjList;
    gFldObjList.count = 0;
    MdlPoolSelect(&gFldModelPool);
    gFldModelPool.modelCapacity = 0x40;
    gFldModelPool.chrCapacity = 0x100;
    gFldModelPool.nodeCapacity = 0x800;
    gFldModelPool.wordCapacity = 0x7D0;
    gFldModelPool.qwordCapacity = 0x7D0;
    gFldModelPool.texSlotCapacity = 0x190;
    return MdlPoolLayout(memory, memory + 0xFA00);
}

void FldObjReset(void) {
    MdlPoolSelect(&gFldModelPool);
    MdlPoolReset();
    gFldObjList.count = 0;
    fldModelTable->count = 0;
}

void FldObjFree(void) {
    MdlPoolSelect(&gFldModelPool);
    FldObjFreeTextures();
    MdlPoolClear();
    gFldObjList.count = 0;
    fldModelTable->count = 0;
}

void FldObjAdd(void *item) {
    s32 count = fldModelTable->count;

    fldModelTable->items[count] = item;
    fldModelTable->count = count + 1;
    FldObjSetupNodes(item);
}

void FldObjLoadTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFldModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != 0) {
            (*(void (**)(s32)) njLoadTextureSlot)(model->textures);
        }
    }
}

void FldObjReleaseTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFldModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != 0) {
            (*(void (**)(s32)) njReleaseTextureSlot)(model->textures);
        }
    }
}

void FldObjFreeTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFldModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != 0) {
            (*(void (**)(s32)) njReleaseTextureSlot)(model->textures);
            model->data = NULL;
        }
    }
}

PoolModel *FldObjGet(s32 index) {
    if (index < 0) {
        return NULL;
    }
    if (index < fldModelTable->count) {
        return fldModelTable->items[index];
    }
    return NULL;
}

PoolModel *FldObjFindById(s32 id) {
    s32 i;

    for (i = 0; i < fldModelTable->count; i++) {
        PoolModel *model = fldModelTable->items[i];

        if (model->id == id) {
            return model;
        }
    }
    return NULL;
}

void FldObjDrawAll(void) {
    s32 i;
    PoolModel *model;

    if (gDebugDispFlags & 4) {
        for (i = 0; i < fldModelTable->count; i++) {
            model = fldModelTable->items[i];
            if (model != NULL) {
                (*(void (**)(s32)) njControl3DSlot)(0x40100000);
                ChrModelDraw(model);
                (*(void (**)(s32)) njControl3DSlot)(0x40100000);
            }
        }
    }
}

void FldObjClearAllMoves(void) {
    s32 temp_a1;
    s32 var_a0;
    u8 *new_var; /* matching quirk */
    void *temp_v0;
    temp_a1 = fldModelTable->count;
    var_a0 = 0;
    if (temp_a1 > 0) {
        do {
            new_var = ((u8 *) (&((s32 *) fldModelTable)[var_a0])) + 4;
            temp_v0 = *((void **) new_var);
            var_a0 += 1;
            if (temp_v0 != 0) {
                *((s32 *) (((u8 *) temp_v0) + 0x48)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x4C)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x50)) = 0;
            }
        }
        while (var_a0 < temp_a1);
    }
}

void FldObjUpdateMotions(void) {
    s32 i;

    for (i = 0; i < fldModelTable->count; i++) {
        ChrMotUpdate(fldModelTable->items[i]);
    }
}

void FldObjSetupNodes(S20DF80 *arg0) {
    S20DF80List *list;
    S20DF80Node *node;
    S20DF80Extra *extra;
    S20DF80Extra *old;

    if (arg0 != 0 && (list = arg0->list) != 0 && (node = list->head) != 0) {
        do {
            if (node->unk8 == 0 && node->unk30 != 0) {
                extra = MdlPoolAllocPart();
                ModelCalcBounds(node->unk30, extra->unkC, extra->unk18);
                old = node->unk30;
                node->unk30 = extra;
                extra->unk8 = old;
                extra->unk2 = 0;
                extra->type = 0x1001;
            }
            node = node->next;
        } while (node != 0);
    }
}
