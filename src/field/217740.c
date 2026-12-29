#include "common.h"
#include "slots.h"

extern u8 D_0023AF10;
extern s32 (*D_0023AF28[2])(f32 *, f32);
extern void ModelDrawNode();

typedef struct {
    u8 pad0[8];
    s32 unk8;
    f32 unkC[3];
    f32 unk18;
} S217490;

void ModelDrawNodeChecked(S217490 *arg0) {
    if (D_0023AF28[D_0023AF10 & 1](arg0->unkC, arg0->unk18) != 0) {
        ModelDrawNode(arg0->unk8);
    }
}

typedef struct {
    u8 pad0[0xC];
    u8 unkC[0xC];
    u8 unk18[0xC];
    u8 unk24[0xC];
} S2177A0;

extern s8 D_0023AF1A;
extern u8 D_249418[];
extern void MtxTranslateVec();
extern void MtxRotateVec();
extern void MtxScaleV();

void ModelNodeApplyTransform(S2177A0 *obj, s32 mask, s32 *args) {
    s32 v[4];
    void *p;
    s32 mode = D_0023AF1A;

    if (mask & 1) {
        p = obj->unkC;
        if (*args++ != 0) {
            njGetCnkMotionPosition(v, mode);
            p = v;
        }
        MtxTranslateVec(p);
    }
    if (mask & 2) {
        p = obj->unk18;
        if (*args++ != 0) {
            njGetCnkMotionRotate(v, mode);
            p = v;
        }
        MtxRotateVec(p);
    }
    if (mask & 0x2000) {
        if (*args++ != 0) {
            njGetCnkMotionQuaternion(D_249418, 0);
            njQuaternion(D_249418);
        } else {
            MtxRotateVec(obj->unk18);
        }
    }
    if (mask & 4) {
        p = obj->unk24;
        if (*args != 0) {
            njGetCnkMotionScale(v, mode);
            p = v;
        }
        MtxScaleV(p);
    }
}

typedef struct  {
    s32 handle;
    void *unk4;
    f32 position[3];
    f32 range;
} S2178F0Model;
typedef struct S2178F0 {
    u16 flags;
    u16 pad2;
    u32 mask;
    S2178F0Model *model;
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
    struct S2178F0 *child;
    struct S2178F0 *next;
    u16 mode;
    u16 pad3A;
    f32 unk3C;
    f32 unk40;
} S2178F0;
extern s8 D_0023AF12;
extern s16 D_0023AF1C;
extern s8 D_0023AF4C;
extern S2178F0 *D_0023AF50;
extern s32 *D_0023AF54;
extern s32 D_0023AF58;
extern f32 D_0023AF60;
extern f32 D_0023AF64;
extern s32 D_0023AF68;
extern s32 D_0023AFE0;
extern void func_002148B0(f32 *);
extern void func_0021A5E8(S2178F0Model *);
extern void func_0021AE98(void *, f32, f32);

void ModelDrawNode(s32 arg) {
    S2178F0 *node = (S2178F0 *) arg;
    u32 mask;
    S2178F0Model *model;
    s32 saved;
    do {
        if (node->flags & 0x1000) {
            ModelDrawNodeChecked((S217490 *) node);
            return;
        }
        func_002148B0(&node->unkC[1]);
        (*((void (**)(void)) njPushMatrixExSlot))();
        mask = node->mask;
        D_0023AF50 = node;
        D_0023AF1C = node->mode;
        if (mask & 0x40) {
            if (!(mask & 1)) {
                MtxTranslateVec(node->unkC);
            }
            if (!(mask & 2)) {
                MtxRotateVec(node->unk18);
            }
            if (!(mask & 4)) {
                MtxScaleV(node->unk24);
            }
            model = node->model;
        } else {
            ModelNodeApplyTransform((S2177A0 *) node, D_0023AF58, D_0023AF54);
            njCnkNextMotionNode();
            D_0023AF54 += D_0023AF4C * 2;
            do {
            } while (0);
            model = node->model;
        }
        saved = 0;
        do {
            if ((D_0023AFE0 != 0) && (!(mask & 0x80))) {
                if (func_00257398(&node->mask, D_0023AF68, 0) != 0) {
                    saved = model->handle;
                    model->handle = D_0023AF68;
                }
            }
        }
        while (0); /* matching quirk */
        D_0023AF60 = node->unk3C;
        D_0023AF64 = node->unk40;
        if (((u16) D_0023AF1C) & 0x80) {
            if ((model != 0) && (model->unk4 != 0)) {
                func_0021AE98(node->model->unk4, node->unk3C, node->unk40);
            }
        }
        if (!(mask & 8)) {
            if (model != 0) {
                do {
                    if (((model->range == 0.0f) || (D_0023AF12 == 0)) || (D_0023AF28[D_0023AF10 & 1](model->position, model->range) != 0)) {
                        if (D_0023AF1C == 0x2A) {
                            njControl3D(0x40200000);
                            func_0021A5E8(model);
                            njControl3D(0x40200000);
                        } else {
                            func_0021A5E8(model);
                        }
                    }
                }
                while (0); /* matching quirk */
            }
        }
        if (saved != 0) {
            model->handle = saved;
        }
        if ((!(mask & 0x10)) && (node->child != 0)) {
            ModelDrawNode((s32) node->child);
        }
        njPopMatrixEx();
        node = node->next;
    }
    while (node != 0);
}
