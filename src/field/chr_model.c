/*
 * Character models: their nodes' placement and lights, motions, and drawing a
 * model tree.
 */

#include "common.h"
#include "field_matrix.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "ninja.h"
#include "field_mdlpool.h"
#include "field_model.h"
#include "field_light.h"

#pragma cc 991111-01
#define fabsf __builtin_fabsf
#define NJM_RAD_TO_ANG(n) ((n) * 65536.0 / (2.0 * 3.141592))

/* njControl3D bits for a model that is not opaque */
#define CTRL_CONSTANT_BLACK 0x810
#define CTRL_CONSTANT_LIGHT 0x820
#define CTRL_CONSTANT_ALL   0x830
#define njControl3DFlags (**(s32 **)0x102034)

/* bits of a node's command */

/* turned on around the chunks of nodes with these draw modes, and off again */
#define CTRL_NODE_SPECIAL 0x40200000

/* the constant colour of the library, alpha first */
typedef struct {
    f32 a, r, g, b;
} ConstantMaterial;

typedef s32 (*CullFunc)(f32 *centre, f32 radius);

extern s8 gModelMotionInterp;
extern f32 gChrPartQuat[4];
extern u8 gFieldNodeScaleDepth;
extern u8 gModelColorOverride;
extern s8 gFieldNodeCullEnabled;
extern u8 gModelLightMode;
extern s8 gModelPointLightResult;
extern u8 gModelLightDimStep;
extern s8 gModelMotionElements;
extern s32 *gModelMotionData;
extern s32 gModelMotionType;
extern f32 gModelOverrideIntensity;
extern f32 gModelOverrideColorR;
extern f32 gModelOverrideColorG;
extern f32 gModelOverrideColorB;
extern s32 gFieldNodeShapeActive;
extern s32 gDrawObjects;
extern CullFunc gFieldNodeCullFuncs[2]; /* unscaled and scaled */
extern s16 gFieldNodeDrawMode;
extern FieldNode *gFieldNodeCurrent;
extern f32 gFieldNodeScrollU;
extern f32 gFieldNodeScrollV;
extern s32 *gFieldNodeShapeBuffer;

extern void func_002148B0(void *); /* empty; it was given what is read next */
extern u8 FldPointLightCollect(f32 *centre, f32 radius);
extern void FldPointLightApplyChr(void);
extern void ModelUvScroll(s16 *plist, f32 u, f32 v);
extern void ModelDrawChunks(FieldNodeModel *model);

void FieldNodeDraw(FieldNode *node);
void ModelDrawNode(FieldNode *node);

#define VEC_SUFFIX Draw
#include "field_vec_funcs.h"

#define OBJ_SUFFIX Draw
#include "field_obj_funcs.h"

/* keeps a motion from moving the node and those below and after it */
void ChrModelDisableNodeMotion(FieldNode *node) {
    do {
        node->state |= FIELD_NODE_STATIC | FIELD_NODE_NO_SHAPE;
        if (node->child != NULL) {
            ChrModelDisableNodeMotion(node->child);
        }
        node = node->next;
    } while (node != NULL);
}

/* Where the model's node number `index` is at a frame of a motion, relative to
 * the node it hangs from. */
s32 ChrModelGetPartXform(ChrModel *model, s32 index, s32 number, f32 frame, NodePose *pose) {
    ChrMotion *motion;
    s32 *data;
    FieldNode *node;
    s32 *angle;
    s32 i;
    s32 count;
    s32 type;
    f32 length;
    f32 x;
    f32 y;
    f32 z;

    motion = ChrModelGetMotion(model, number);
    if (motion == NULL) {
        return 0;
    }
    node = model->root;
    (*(void (**)(ChrMotion *, f32)) njSetCnkMotionSlot)(motion, frame);
    angle = pose->angle;
    count = motion->u.info & 0xF;
    data = motion->data;
    type = motion->type;
    gModelMotionInterp = (motion->u.info >> 6) & 3;
    for (i = 0; i != index; i++) {
        node++;
        data += count * 2;
        njCnkNextMotionNode();
    }
    if (type & CHR_MOTION_POS) {
        if (*data++ != 0) {
            njGetCnkMotionPosition(pose, gModelMotionInterp);
        } else {
            pose->pos[0] = node->pos[0];
            pose->pos[1] = node->pos[1];
            pose->pos[2] = node->pos[2];
        }
    }
    if (type & CHR_MOTION_ANGLE) {
        if (*data++ != 0) {
            njGetCnkMotionRotate(angle, gModelMotionInterp);
        } else {
            *angle++ = node->angle[0];
            *angle++ = node->angle[1];
            *angle = node->angle[2];
            angle -= 2;
        }
    }
    if (type & CHR_MOTION_QUAT) {
        if (*data != 0) {
            /* only a turn about one of the axes comes out right */
            (*(void (**)(f32 *, s32)) njGetCnkMotionQuaternionSlot)(gChrPartQuat, 0);
            length = acosf(gChrPartQuat[0]);
            x = gChrPartQuat[1] / sinf(length);
            y = gChrPartQuat[2] / sinf(length);
            z = gChrPartQuat[3] / sinf(length);
            length += length;
            do {
                if (fabsf(x) >= 0.99f) {
                    if (x < 0.0f) {
                        length = -length;
                    }
                    *angle++ = NJM_RAD_TO_ANG(length);
                    angle[0] = 0;
                    angle[1] = 0;
                    break;
                }
                if (fabsf(y) >= 0.99f) {
                    if (y < 0.0f) {
                        length = -length;
                    }
                    *angle++ = 0;
                    angle[0] = NJM_RAD_TO_ANG(length);
                    angle[1] = 0;
                    break;
                }
                if (fabsf(z) >= 0.99f) {
                    if (z < 0.0f) {
                        length = -length;
                    }
                    *angle++ = 0;
                    *angle++ = 0;
                    *angle = NJM_RAD_TO_ANG(length);
                    break;
                }
                *angle++ = 0;
                angle[0] = 0;
                angle[1] = 0;
            } while (0);
        } else {
            *angle++ = node->angle[0];
            angle[0] = node->angle[1];
            angle[1] = node->angle[2];
        }
    }
    return 0;
}

/* the node, those after it and all below them */
s32 ChrModelCountParts(FieldNode *node) {
    s32 count = 0;

    if (node == NULL) {
        return 0;
    }
    do {
        if (node->child != NULL) {
            count += ChrModelCountParts(node->child);
        }
        node = node->next;
        count++;
    } while (node != NULL);
    return count;
}

/* the node of the part with this id */
FieldNode *ChrModelFindPart(ChrModel *model, s32 id) {
    ChrModelParts *parts = model->parts;
    s32 i;

    if (parts == NULL) {
        return NULL;
    }
    for (i = 0;; i++) {
        if (parts->entries[i].id == id) {
            return &model->root[parts->entries[i].node];
        }
        if (parts->entries[i].id == 0) {
            return NULL;
        }
    }
}

/* the frame a motion ends on: one that loops has its first frame again as its last */
f32 ChrModelMotionLastFrame(ChrModel *model, s32 number) {
    ChrMotion *motion;

    if (model == NULL) {
        return 0.0f;
    }
    motion = ChrModelGetMotion(model, number);
    if (motion == NULL) {
        return 0.0f;
    }
    if (model->attr & CHR_MODEL_LOOP) {
        return motion->frames - 2;
    }
    return motion->frames - 1;
}

/* whether the model's motion is on its last frame */
s32 ChrMotIsEnd(ChrModel *model) {
    ChrMotion *motion;
    f32 frame;

    if (model != NULL) {
        motion = ChrModelGetMotion(model, model->motion);
        if (motion == NULL) {
            return 1;
        }
        frame = model->frame;
        if (frame + 2.0f < motion->frames) {
            return 0;
        }
        if (model->attr & CHR_MODEL_LOOP) {
            if (frame + 2.0f == motion->frames) {
                return 1;
            }
        } else {
            if (frame + 1.0f == motion->frames) {
                return 1;
            }
        }
        return 0;
    }
}

/* takes the model's motion on by its speed */
void ChrMotUpdate(ChrModel *model) {
    ChrMotion *motion;
    f32 frame;
    f32 speed;
    f32 end;
    s32 attr;

    if (model == NULL) {
        return;
    }
    attr = model->attr;
    if (!(attr & CHR_MODEL_MOTION)) {
        return;
    }
    if (!(attr & CHR_MODEL_PLAYING)) {
        return;
    }
    if (!(attr & CHR_MODEL_PAUSED)) {
        motion = ChrModelGetMotion(model, model->motion);
        if (motion != NULL) {
            frame = model->frame;
            speed = model->motSpeed;
            end = motion->frames - 1;
            if (frame < 0.0f) {
                model->frame = 0.0f;
            } else if (model->attr & CHR_MODEL_LOOP) {
                frame += speed;
                if (end <= frame) {
                    model->frame = 0.0f;
                } else {
                    model->frame = frame;
                }
            } else {
                if (end <= frame) {
                    model->frame = end;
                } else {
                    model->frame = frame + speed;
                }
            }
        }
    }
}

ChrMotion *ChrModelGetMotion(ChrModel *model, s32 number) {
    ChrMotionEntry *list;
    s32 i;

    if (model == NULL || (list = !(number & CHR_MOTION_SECOND) ? model->source->motions : model->source->motions2) == NULL) {
        return NULL;
    }
    for (i = 0; list[i].number != 0; i++) {
        if (list[i].number == (number & 0x7F)) {
            return list[i].motion;
        }
    }
    return NULL;
}

ChrMotionEntry *ChrModelFindMotion(ChrModel *model, s32 number) {
    ChrMotionEntry *list;
    s32 i;

    if (model == NULL || (list = !(number & CHR_MOTION_SECOND) ? model->source->motions : model->source->motions2) == NULL) {
        return NULL;
    }
    for (i = 0; list[i].number != 0; i++) {
        if (list[i].number == (number & 0x7F)) {
            return &list[i];
        }
    }
    return NULL;
}

/* sets the library up to draw the model as opaque as its alpha says */
void ChrModelAlphaSet(ChrModel *model) {
    ConstantMaterial color;
    f32 alpha;
    s32 mode;

    if (model->alpha == 0xFF) {
        njControl3D(njControl3DFlags & ~CTRL_CONSTANT_ALL);
    } else {
        alpha = model->alpha / 255.0f;
        if (model->blend & 1) {
            mode = CTRL_CONSTANT_BLACK;
            color.r = 0.0f;
            color.g = 0.0f;
            color.b = 0.0f;
            color.a = alpha;
        } else {
            mode = CTRL_CONSTANT_LIGHT;
            color.a = alpha - 1.0f;
            color.r = 0.0f;
            color.g = 0.0f;
            color.b = 0.0f;
        }
        njControl3D(njControl3DFlags | mode);
        njSetConstantAttr(0xFFFFFFFF, 0x800);
        njSetConstantMaterial(&color);
    }
}

/* draws a model where and as it is, unless it is out of sight */
void ChrModelDraw(ChrModel *model) {
    ChrMotionEntry *entry;
    ChrMotion *motion;
    ChrMotion *shape;
    s32 skip;
    u16 attr;
    s32 found;
    s32 visible;

    skip = model->flags;
    if ((skip & FIELD_NODE_NO_DRAW) || model->alpha == 0) {
        return;
    }
    ChrModelAlphaSet(model);
    func_002148B0(model->root);
    attr = model->attr;
    njPushMatrixEx();
    gModelLightDimStep = model->dim;
    gModelLightMode = (model->attr >> 3) & 3;
    gModelColorOverride = 0;
    if (attr & CHR_MODEL_COLOR) {
        gModelColorOverride = 1;
        gModelOverrideIntensity = model->color[0];
        gModelOverrideColorR = model->color[1];
        gModelOverrideColorG = model->color[2];
        gModelOverrideColorB = model->color[3];
    }
    if (model->texList != NULL) {
        njSetTexture(model->texList);
    }
    if (attr & CHR_MODEL_ATTACHED) {
        MtxLoad(model->attached);
    }
    if (!(skip & FIELD_NODE_NO_TRANSLATE)) {
        MtxTranslateVec(model->pos);
    }
    if (!(skip & FIELD_NODE_NO_ROTATE)) {
        MtxRotateVec(model->ang);
    }
    if (!(skip & FIELD_NODE_NO_SCALE)) {
        gFieldNodeScaleDepth = 1;
        MtxScaleV(model->scl);
    }
    found = 0;
    if (attr & CHR_MODEL_MOTION) {
        entry = ChrModelFindMotion(model, model->motion);
        if (entry != NULL) {
            found = 1;
            motion = entry->motion;
            shape = entry->shape;
        }
    }
    do {
        if (attr & CHR_MODEL_NO_CULL) {
            visible = 2;
        } else {
            if (model->radius <= 0.0f) {
                break;
            }
            visible = gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](model->centre, model->radius);
            if (visible == 0) {
                break;
            }
        }
        gDrawObjects++;
        gFieldNodeCullEnabled = 1;
        if (visible == 2) {
            gFieldNodeCullEnabled = 0;
        }
        gModelPointLightResult = FldPointLightCollect(model->centre, model->radius);
        FldPointLightApplyChr();
        func_002148B0(model->root);
        if (!found) {
            FieldNodeDraw(model->root);
            break;
        }
        gModelMotionData = motion->data;
        gModelMotionType = motion->type;
        gModelMotionElements = motion->u.info & 0xF;
        gModelMotionInterp = (motion->u.info >> 6) & 3;
        (*(void (**)(ChrMotion *, f32)) njSetCnkMotionSlot)(motion, model->frame);
        gFieldNodeShapeActive = 0;
        if (shape != NULL) {
            gFieldNodeShapeActive = 1;
            (*(void (**)(ChrMotion *, f32, s32)) njCnkSetShapeMotionSlot)(shape, model->frame, 0x29);
        }
        ModelDrawNode(model->root);
    } while (0);
    njPopMatrixEx();
    gFieldNodeScaleDepth = 0;
}

void FieldNodeDrawCulled(FieldNode *node) {
    if (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](node->pos, FIELD_NODE_RADIUS(node)) != 0) {
        FieldNodeDraw((FieldNode *) node->model);
    }
}

/* draws a node, those after it and all below them */
void FieldNodeDraw(FieldNode *node) {
    FieldNodeModel *model;
    s32 skip;
    s32 scaled;
    f32 u;
    f32 v;

    do {
        if (node->flags & FIELD_NODE_BOUNDS) {
            FieldNodeDrawCulled(node);
            break;
        }
        func_002148B0(&node->pos[1]);
        scaled = 0;
        gFieldNodeCurrent = node;
        njPushMatrixEx();
        skip = node->state;
        gFieldNodeDrawMode = node->command;
        if (!(skip & FIELD_NODE_NO_TRANSLATE)) {
            MtxTranslateVec(node->pos);
        }
        if (!(skip & FIELD_NODE_NO_ROTATE)) {
            MtxRotateVec(node->angle);
        }
        if (!(skip & FIELD_NODE_NO_SCALE)) {
            gFieldNodeScaleDepth++;
            scaled = 1;
            MtxScaleV(node->scale);
        }
        u = node->scrollU;
        v = node->scrollV;
        gFieldNodeScrollU = u;
        gFieldNodeScrollV = v;
        if (gFieldNodeDrawMode & NODE_MODE_SCROLL) {
            if (node->model != NULL && node->model->plist != NULL) {
                ModelUvScroll(node->model->plist, gFieldNodeScrollU, gFieldNodeScrollV);
            }
        }
        model = node->model;
        do {
            if ((skip & FIELD_NODE_NO_DRAW) || model == NULL) {
                break;
            }
            if (model->radius != 0.0f && gFieldNodeCullEnabled != 0
                && gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](model->centre, model->radius) == 0) {
                break;
            }
            if (gFieldNodeDrawMode == (NODE_MODE_UNLIT | NODE_MODE_BILLBOARD | NODE_MODE_ON)
                || gFieldNodeDrawMode == (NODE_MODE_UNLIT | NODE_MODE_CAMERA_PITCH | NODE_MODE_BILLBOARD | NODE_MODE_ON)
                || gFieldNodeDrawMode == (NODE_MODE_UNLIT | NODE_MODE_ON)) {
                njControl3D(CTRL_NODE_SPECIAL);
                ModelDrawChunks(model);
                njControl3D(CTRL_NODE_SPECIAL);
            } else {
                ModelDrawChunks(model);
            }
        } while (0);
        do { /* matching quirk: a branch to here keeps its empty delay slot; no other shape of the block above did it */
        } while (0);
        if (!(skip & FIELD_NODE_NO_CHILDREN) && node->child != NULL) {
            FieldNodeDraw(node->child);
        }
        gFieldNodeScaleDepth -= scaled;
        njPopMatrixEx();
        node = node->next;
    } while (node != NULL);
}

void ModelDrawNodeChecked(FieldNode *node) {
    if (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](node->pos, FIELD_NODE_RADIUS(node)) != 0) {
        ModelDrawNode((FieldNode *) node->model);
    }
}

/* Moves the matrix to a node's place at the motion's frame; what the motion has
 * no keys for is as the node has it. */
void ModelNodeApplyTransform(FieldNode *node, s32 type, s32 *keys) {
    union {
        f32 vector[3];
        s32 angle[3];
        s32 align[4];
    } value;
    void *from;
    s32 mode = gModelMotionInterp;

    if (type & CHR_MOTION_POS) {
        from = node->pos;
        if (*keys++ != 0) {
            njGetCnkMotionPosition(&value, mode);
            from = &value;
        }
        MtxTranslateVec(from);
    }
    if (type & CHR_MOTION_ANGLE) {
        from = node->angle;
        if (*keys++ != 0) {
            njGetCnkMotionRotate(&value, mode);
            from = &value;
        }
        MtxRotateVec(from);
    }
    if (type & CHR_MOTION_QUAT) {
        if (*keys++ != 0) {
            njGetCnkMotionQuaternion(gChrPartQuat, 0);
            njQuaternion(gChrPartQuat);
        } else {
            MtxRotateVec(node->angle);
        }
    }
    if (type & CHR_MOTION_SCALE) {
        from = node->scale;
        if (*keys != 0) {
            njGetCnkMotionScale(&value, mode);
            from = &value;
        }
        MtxScaleV(from);
    }
}

/* draws a node, those after it and all below them as the motion has them */
void ModelDrawNode(FieldNode *node) {
    u32 skip;
    FieldNodeModel *model;
    s32 *saved;

    do {
        if (node->flags & FIELD_NODE_BOUNDS) {
            ModelDrawNodeChecked(node);
            return;
        }
        func_002148B0(&node->pos[1]);
        njPushMatrixEx();
        skip = node->state;
        gFieldNodeCurrent = node;
        gFieldNodeDrawMode = node->command;
        if (skip & FIELD_NODE_STATIC) {
            if (!(skip & FIELD_NODE_NO_TRANSLATE)) {
                MtxTranslateVec(node->pos);
            }
            if (!(skip & FIELD_NODE_NO_ROTATE)) {
                MtxRotateVec(node->angle);
            }
            if (!(skip & FIELD_NODE_NO_SCALE)) {
                MtxScaleV(node->scale);
            }
            model = node->model;
        } else {
            ModelNodeApplyTransform(node, gModelMotionType, gModelMotionData);
            njCnkNextMotionNode();
            gModelMotionData += gModelMotionElements * 2;
            do { /* matching quirk: keeps the read of the model after the store */
            } while (0);
            model = node->model;
        }
        saved = NULL;
        do {
            if (gFieldNodeShapeActive == 0 || (skip & FIELD_NODE_NO_SHAPE)) {
                break;
            }
            if (func_00257398(&node->state, gFieldNodeShapeBuffer, 0) != 0) {
                saved = model->vlist;
                model->vlist = gFieldNodeShapeBuffer;
            }
        } while (0);
        gFieldNodeScrollU = node->scrollU;
        gFieldNodeScrollV = node->scrollV;
        if (gFieldNodeDrawMode & NODE_MODE_SCROLL) {
            if (model != NULL && model->plist != NULL) {
                ModelUvScroll(node->model->plist, node->scrollU, node->scrollV);
            }
        }
        do {
            if ((skip & FIELD_NODE_NO_DRAW) || model == NULL) {
                break;
            }
            if (model->radius != 0.0f && gFieldNodeCullEnabled != 0
                && gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](model->centre, model->radius) == 0) {
                break;
            }
            if (gFieldNodeDrawMode == (NODE_MODE_UNLIT | NODE_MODE_BILLBOARD | NODE_MODE_ON)) {
                njControl3D(CTRL_NODE_SPECIAL);
                ModelDrawChunks(model);
                njControl3D(CTRL_NODE_SPECIAL);
            } else {
                ModelDrawChunks(model);
            }
        } while (0);
        if (saved != NULL) {
            model->vlist = saved;
        }
        if (!(skip & FIELD_NODE_NO_CHILDREN) && node->child != NULL) {
            ModelDrawNode(node->child);
        }
        njPopMatrixEx();
        node = node->next;
    } while (node != NULL);
}

#define LIGHT_SUFFIX Draw
#define LightGetColor func_00217BB8
#define LightSetSpotAngles LightSetAngleDraw
#include "field_light_funcs.h"
