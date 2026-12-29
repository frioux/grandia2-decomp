#include "common.h"
#include "slots.h"

typedef struct {
    s32 *data;
    s32 count;
    u16 flags;
    u16 info;
} CnkMotion;
typedef struct {
    s32 id;
    CnkMotion *motion;
    void *shape;
} MotionEntry;
typedef struct {
    u8 pad0[4];
    s32 mask;
    f32 unk8[3];
    f32 unk14[3];
    f32 unk20[3];
    void *matrix;
    u8 pad30[2];
    u16 flags;
    u8 pad34[2];
    u8 active;
    u8 alpha;
    s16 motion;
    u8 pad3A[6];
    f32 frame;
    u8 pad44[0x10];
    f32 vec[3];
    f32 time;
    void *extra;
    u8 pad68[4];
    f32 colour[4];
    void *child;
} S217190;
extern u8 D_0023AF10;
extern u8 D_0023AF11;
extern s8 D_0023AF12;
extern u8 D_0023AF13;
extern s8 D_0023AF14;
extern u8 D_0023AF16;
extern s8 D_0023AF1A;
extern u8 D_0023AF4C;
extern s32 D_0023AF54;
extern s32 D_0023AF58;
extern f32 D_0023AF6C;
extern f32 D_0023AF70;
extern f32 D_0023AF74;
extern f32 D_0023AF78;
extern s32 D_0023AFE0;
extern s32 gDrawObjects;
extern s32 (*D_0023AF28[2])(f32 *, f32);
extern void func_002170A0(void);
extern void func_002148B0();
extern void MtxLoad();
extern void MtxTranslateVec();
extern void MtxRotateVec();
extern void MtxScaleV();
extern MotionEntry *ChrModelFindMotion(S217190 *, s32);
extern void FieldNodeDraw(void *);
extern void ModelDrawNode();
extern u8 func_00219428(f32 *, f32);
extern void func_00219698(void);

void func_00217190(S217190 *obj) {
    MotionEntry *entry;
    CnkMotion *motion;
    void *shape;
    s32 mask;
    u16 flags;
    s32 found;
    s32 mode;

    mask = obj->mask;
    if ((mask & 8) || obj->active == 0) {
        return;
    }
    {
        func_002170A0();
        func_002148B0(obj->matrix);
        flags = obj->flags;
        njPushMatrixEx();
        D_0023AF16 = obj->alpha;
        D_0023AF13 = (obj->flags >> 3) & 3;
        D_0023AF11 = 0;
        if (flags & 0x40) {
            D_0023AF11 = 1;
            D_0023AF6C = obj->colour[0];
            D_0023AF70 = obj->colour[1];
            D_0023AF74 = obj->colour[2];
            D_0023AF78 = obj->colour[3];
        }
        if (obj->extra != NULL) {
            njSetTexture(obj->extra);
        }
        if (flags & 0x80) {
            MtxLoad(obj->child);
        }
        if (!(mask & 1)) {
            MtxTranslateVec(obj->unk8);
        }
        if (!(mask & 2)) {
            MtxRotateVec(obj->unk14);
        }
        if (!(mask & 4)) {
            D_0023AF10 = 1;
            MtxScaleV(obj->unk20);
        }
        found = 0;
        if (flags & 0x400) {
            entry = ChrModelFindMotion(obj, obj->motion);
            if (entry != NULL) {
                found = 1;
                motion = entry->motion;
                shape = entry->shape;
            }
        }
        do {
            if (flags & 2) {
                mode = 2;
            draw:
                gDrawObjects++;
                D_0023AF12 = 1;
                if (mode == 2) {
                    D_0023AF12 = 0;
                }
                D_0023AF14 = func_00219428(obj->vec, obj->time);
                func_00219698();
                func_002148B0(obj->matrix);
                if (!found) {
                    FieldNodeDraw(obj->matrix);
                    goto out;
                }
                D_0023AF54 = (s32) motion->data;
                D_0023AF58 = motion->flags;
                D_0023AF4C = motion->info & 0xF;
                D_0023AF1A = (motion->info >> 6) & 3;
                (*(void (**)(void *, f32)) njSetCnkMotionSlot)(motion, obj->frame);
                D_0023AFE0 = 0;
                if (shape != NULL) {
                    D_0023AFE0 = 1;
                    (*(void (**)(void *, f32, s32)) njCnkSetShapeMotionSlot)(shape, obj->frame, 0x29);
                }
                ModelDrawNode(obj->matrix);
            } else if (!(obj->time <= 0.0f)) {
                mode = D_0023AF28[D_0023AF10 & 1](obj->vec, obj->time);
                if (mode != 0)
                    goto draw;
            }
        } while (0);
    out:;
        njPopMatrixEx();
        D_0023AF10 = 0;
    }
}
