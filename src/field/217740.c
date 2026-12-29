#include "common.h"
#include "slots.h"

extern u8 gFieldNodeScaleDepth;
extern s32 (*gFieldNodeCullFuncs[2])(f32 *, f32);
extern void ModelDrawNode();

typedef struct {
    u8 pad0[8];
    s32 unk8;
    f32 unkC[3];
    f32 unk18;
} S217490;

void ModelDrawNodeChecked(S217490 *arg0) {
    if (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](arg0->unkC, arg0->unk18) != 0) {
        ModelDrawNode(arg0->unk8);
    }
}

typedef struct {
    u8 pad0[0xC];
    u8 unkC[0xC];
    u8 unk18[0xC];
    u8 unk24[0xC];
} S2177A0;

extern s8 gModelMotionInterp;
extern u8 gChrPartQuat[];
extern void MtxTranslateVec();
extern void MtxRotateVec();
extern void MtxScaleV();

void ModelNodeApplyTransform(S2177A0 *obj, s32 mask, s32 *args) {
    s32 v[4];
    void *p;
    s32 mode = gModelMotionInterp;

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
            njGetCnkMotionQuaternion(gChrPartQuat, 0);
            njQuaternion(gChrPartQuat);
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
extern s8 gFieldNodeCullEnabled;
extern s16 gFieldNodeDrawMode;
extern s8 gModelMotionElements;
extern S2178F0 *gFieldNodeCurrent;
extern s32 *gModelMotionData;
extern s32 gModelMotionType;
extern f32 gFieldNodeScrollU;
extern f32 gFieldNodeScrollV;
extern s32 gFieldNodeShapeBuffer;
extern s32 gFieldNodeShapeActive;
extern void func_002148B0(f32 *);
extern void ModelDrawChunks(S2178F0Model *);
extern void ModelUvScroll(void *, f32, f32);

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
        gFieldNodeCurrent = node;
        gFieldNodeDrawMode = node->mode;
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
            ModelNodeApplyTransform((S2177A0 *) node, gModelMotionType, gModelMotionData);
            njCnkNextMotionNode();
            gModelMotionData += gModelMotionElements * 2;
            do {
            } while (0);
            model = node->model;
        }
        saved = 0;
        do {
            if ((gFieldNodeShapeActive != 0) && (!(mask & 0x80))) {
                if (func_00257398(&node->mask, gFieldNodeShapeBuffer, 0) != 0) {
                    saved = model->handle;
                    model->handle = gFieldNodeShapeBuffer;
                }
            }
        }
        while (0); /* matching quirk */
        gFieldNodeScrollU = node->unk3C;
        gFieldNodeScrollV = node->unk40;
        if (((u16) gFieldNodeDrawMode) & 0x80) {
            if ((model != 0) && (model->unk4 != 0)) {
                ModelUvScroll(node->model->unk4, node->unk3C, node->unk40);
            }
        }
        if (!(mask & 8)) {
            if (model != 0) {
                do {
                    if (((model->range == 0.0f) || (gFieldNodeCullEnabled == 0)) || (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](model->position, model->range) != 0)) {
                        if (gFieldNodeDrawMode == 0x2A) {
                            njControl3D(0x40200000);
                            ModelDrawChunks(model);
                            njControl3D(0x40200000);
                        } else {
                            ModelDrawChunks(model);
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
