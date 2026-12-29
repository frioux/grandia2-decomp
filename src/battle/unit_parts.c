/* Where the parts of the units' models are, as spheres worked out from the
 * pose when somebody asks; and drawing a model with a function called at
 * certain of its nodes. */
#include "common.h"
#include "slots.h"
#include "btl_files.h"
#include "btl_unit.h"

extern s32 btlUnitSpheresValid[BATTLE_UNITS];
extern PartSphere *btlUnitSpheres[BATTLE_UNITS];
extern s32 modelNodeNumber;

/* matching quirk: the three that walk a tree want these without a result */
#define PUSH_MATRIX ((void (*)(void))*(s32 *)njPushMatrixExSlot)
#define MOTION_TRANSFORM ((void (*)(s32, NJS_OBJECT *, s32))*(s32 *)njCnkMotionTransformXYZSlot)

f32 *ModelTreeCalcSpheres(NJS_OBJECT *node, f32 *out);
void DrawModelTree(NJS_OBJECT *node);
void DrawModelTreeMulti(NJS_OBJECT *node);

void ModelTreeCountNodes(NJS_OBJECT *node, s32 *count) {
    (*count)++;
    if (node->child != NULL) {
        ModelTreeCountNodes(node->child, count);
    }
    if (node->sibling != NULL) {
        ModelTreeCountNodes(node->sibling, count);
    }
}

void UnitPartsInit(void) {
    s32 i;
    s32 j;
    s32 count;
    s32 *valid = btlUnitSpheresValid;
    Actor *unit;

    for (j = 0; j < BATTLE_UNITS; j++) {
        *valid++ = 0;
    }
    unit = btlUnits;
    for (i = 0; i < BATTLE_UNITS; i++, unit++) {
        if (unit->life != 0) {
            count = 0;
            ModelTreeCountNodes(unit->model, &count);
            btlUnitSpheres[i] = BattleAlloc((count + 1) * sizeof(PartSphere));
        } else {
            btlUnitSpheres[i] = NULL;
        }
    }
    modelNodeHook.top = -1;
}

/* Poses a unit's model and notes a sphere for each node: the place of the unit
 * first, then the nodes in the order of the tree. */
void UnitPartsUpdate(Actor *unit) {
    f32 *p;
    f32 *trail;
    f32 *end;

    if (unit->owner != 0) {
        p = (f32 *)btlUnitSpheres[unit->index];
        *p++ = unit->position.x;
        *p++ = unit->position.y;
        *p++ = unit->position.z;
        *p++ = 0.0f;
        *p++ = unit->position.x;
        *p++ = unit->position.y;
        *p++ = unit->position.z;
        p[4] = -1.0f;
        *p = 0.0f;
    } else {
        njSetCnkMotion(unit->motion, unit->frame);
        njPushMatrixEx();
        njUnitMatrix(0);
        njTranslate(0, unit->position.x, unit->position.y, unit->position.z);
        njRotateXYZ(0, unit->angleX, unit->angle, unit->angleZ);
        njScale(0, unit->scale[0], unit->scale[1], unit->scale[2]);
        njCnkNextMotionNode();
        trail = (f32 *)btlUnitSpheres[unit->index];
        end = trail;
        *trail++ = unit->position.x;
        end += 4;
        *trail++ = unit->position.y;
        *trail++ = unit->position.z;
        unit->model->child = unit->model->child; /* matching quirk */
        *trail = 0.0f;
        end = ModelTreeCalcSpheres(unit->model->child, end);
        end[3] = -1.0f;
        njPopMatrixEx();
    }
    btlUnitSpheresValid[unit->index] = 1;
}

f32 *ModelTreeCalcSpheres(NJS_OBJECT *node, f32 *out) {
    f32 origin[3];

    PUSH_MATRIX();
    MOTION_TRANSFORM(0, node, 0);
    if (node->model != NULL) {
        njCalcPoint(0, &((NJS_CNK_MODEL *)node->model)->center, out);
        out += 3;
        if (node->evalflags & 8) {
            *out = 0.0f;
        } else {
            *out = ((NJS_CNK_MODEL *)node->model)->r;
        }
    } else {
        origin[0] = origin[1] = origin[2] = 0.0f;
        njCalcPoint(0, origin, out);
        out += 3;
        *out = 0.0f;
    }
    out++;
    if (node->child != NULL) {
        out = ModelTreeCalcSpheres(node->child, out);
    }
    njPopMatrixEx();
    if (node->sibling != NULL) {
        out = ModelTreeCalcSpheres(node->sibling, out);
    }
    return out;
}

PartSphere *UnitPartPosition(s32 unit, s32 index) {
    if ((u32)unit >= BATTLE_UNITS || btlUnits[unit].life == 0) {
        return btlUnitSpheres[0];
    }
    if (btlUnitSpheresValid[unit] == 0) {
        UnitPartsUpdate(&btlUnits[unit]);
    }
    return &btlUnitSpheres[unit][index];
}

void BtlUnitSpheresClear(void) {
    s32 *valid = btlUnitSpheresValid;
    s32 i;

    for (i = 11; i >= 0; i--) {
        *valid++ = 0;
    }
}

/* The height of the highest point of a unit's parts. */
f32 BtlUnitTop(s32 unit) {
    PartSphere *s;
    f32 top;

    if (btlUnits[unit].owner != 0) {
        return btlUnits[unit].position.y + 100.0f;
    }
    top = 0.0f;
    s = UnitPartPosition(unit, 0);
    while (1) {
        s++;
        if (s->radius <= 0.0f) {
            if (s->radius < 0.0f) {
                return top;
            }
            continue;
        }
            if (top < s->p.y + s->radius) {
                top = s->p.y + s->radius;
            }
    }
}

/* And of the lowest. */
f32 BtlUnitBottom(s32 unit) {
    PartSphere *s;
    f32 top;

    if (btlUnits[unit].owner != 0) {
        return btlUnits[unit].position.y;
    }
    top = 500.0f;
    s = UnitPartPosition(unit, 0);
    while (1) {
        s++;
        if (s->radius <= 0.0f) {
            if (s->radius < 0.0f) {
                return top;
            }
            continue;
        }
            if (s->p.y - s->radius < top) {
                top = s->p.y - s->radius;
            }
    }
}

void ModelDrawHooked(NJS_OBJECT *model) {
    modelNodeNumber = 0;
    njPushMatrixEx();
    njCnkMotionTransformXYZ(0, model, 0);
    DrawModelTree(model->child);
    njPopMatrixEx();
}

/* Draws a model tree, calling back before nodes the mark stack names. */
void DrawModelTree(NJS_OBJECT *node) {
    if (modelNodeHook.top >= 0 && modelNodeHook.marks[modelNodeHook.top] == ++modelNodeNumber) {
        modelNodeHook.callback(node, modelNodeNumber);
        while (modelNodeHook.marks[--modelNodeHook.top] == modelNodeNumber) {
        }
    }
    PUSH_MATRIX();
    MOTION_TRANSFORM(0, node, 0);
    if (node->model != NULL && !(node->evalflags & 8)) {
        njCnkEasyDrawModel(node->model);
    }
    if (node->child != NULL) {
        DrawModelTree(node->child);
    }
    njPopMatrixEx();
    if (node->sibling != NULL) {
        DrawModelTree(node->sibling);
    }
}

void ModelMultiDrawHooked(NJS_OBJECT *model) {
    modelNodeNumber = 0;
    njPushMatrixEx();
    njCnkMotionTransformXYZ(0, model, 0);
    DrawModelTreeMulti(model->child);
    njPopMatrixEx();
}

/* DrawModelTree for multi-texture models. */
void DrawModelTreeMulti(NJS_OBJECT *node) {
    if (modelNodeHook.top >= 0 && modelNodeHook.marks[modelNodeHook.top] == ++modelNodeNumber) {
        modelNodeHook.callback(node, modelNodeNumber + 0x1000);
        while (modelNodeHook.marks[--modelNodeHook.top] == modelNodeNumber) {
        }
    }
    PUSH_MATRIX();
    MOTION_TRANSFORM(0, node, 0);
    if (node->model != NULL && !(node->evalflags & 8)) {
        njCnkEasyMultiDrawModel(node->model);
    }
    if (node->child != NULL) {
        DrawModelTreeMulti(node->child);
    }
    njPopMatrixEx();
    if (node->sibling != NULL) {
        DrawModelTreeMulti(node->sibling);
    }
}
