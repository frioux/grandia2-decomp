/* Separately posed parts of a unit's model and the spheres around it; drawing a model tree with a hook. */
#include "common.h"
#include "slots.h"

typedef struct Root001182E8 {
    u8 pad0[0x2C];
    void *child;
} Root001182E8;

typedef struct {
    s32 id;
    s32 flying;
    u8 pad8[0x18];
    Root001182E8 *root;
    u8 pad24[4];
    s32 motion;
    u8 pad2C[0xC];
    f32 frame;
    u8 pad3C[0x44];
    f32 x;
    f32 y;
    f32 z;
    u8 pad8C[0x18];
    s32 rx;
    s32 ry;
    s32 rz;
    u8 padB0[4];
    f32 sx;
    f32 sy;
    f32 sz;
} Unit001182E8;

typedef struct {
    u8 pad0[0x48];
    s32 used;
    u8 pad4C[0x208];
} Unit001185B8;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} PartSphere;

typedef struct {
    u8 pad0[8];
    f32 position[3];
    f32 radius;
} Hit001184A8;

typedef struct Node001184A8 {
    s32 flags;
    Hit001184A8 *hit;
    u8 pad8[0x24];
    struct Node001184A8 *child;
    struct Node001184A8 *next;
} Node001184A8;

typedef struct {
    u8 unk0[0x4];
    s32 flying;
    u8 unk8[0x40];
    s32 used;
    u8 unk4C[0x38];
    f32 height;
    u8 unk88[0x1CC];
} PartUnit;

typedef struct {
    u8 pad[0x2C];
    s32 unk2C;
} Unk1187E0;

typedef struct Node00118848 {
    s32 flags;
    void *model;
    u8 unk8[0x24];
    struct Node00118848 *child;
    struct Node00118848 *next;
} Node00118848;

typedef struct {
    s32 top;
    void (*callback)(Node00118848 *, s32);
    s32 marks[1];
} MarkStack00118848;

typedef struct {
    u8 pad[0x2C];
    s32 unk2C;
} Unk118970;

extern s32 btlUnitSpheresValid[];
extern PartSphere *btlUnitSpheres[];
extern PartUnit btlUnits[];
extern s32 modelNodeNumber;
extern MarkStack00118848 modelNodeHook;

f32 *ModelTreeCalcSpheres(Node001184A8 *node, f32 *out);
void DrawModelTree(Node00118848 *node);
void DrawModelTreeMulti(Node00118848 *node);

void UnitPartsUpdate(Unit001182E8 *unit) {
    f32 *p;
    f32 *trail;
    f32 *end;

    if (unit->flying != 0) {
        p = (f32 *)btlUnitSpheres[unit->id];
        *p++ = unit->x;
        *p++ = unit->y;
        *p++ = unit->z;
        *p++ = 0.0f;
        *p++ = unit->x;
        *p++ = unit->y;
        *p++ = unit->z;
        p[4] = -1.0f;
        *p = 0.0f;
    } else {
        ((void (*)(s32, f32)) *(s32 *)njSetCnkMotionSlot)(unit->motion, unit->frame);
        ((s32 (*)(void)) *(s32 *)njPushMatrixExSlot)();
        ((void (*)(s32)) *(s32 *)njUnitMatrixSlot)(0);
        ((void (*)(s32, f32, f32, f32)) *(s32 *)njTranslateSlot)(0, unit->x, unit->y, unit->z);
        ((void (*)(s32, s32, s32, s32)) *(s32 *)njRotateXYZSlot)(0, unit->rx, unit->ry, unit->rz);
        ((void (*)(s32, f32, f32, f32)) *(s32 *)njScaleSlot)(0, unit->sx, unit->sy, unit->sz);
        ((void (*)(void)) *(s32 *)njCnkNextMotionNodeSlot)();
        trail = (f32 *)btlUnitSpheres[unit->id];
        end = trail;
        *trail++ = unit->x;
        end += 4;
        *trail++ = unit->y;
        *trail++ = unit->z;
        unit->root->child = unit->root->child; /* matching quirk */
        *trail = 0.0f;
        end = ModelTreeCalcSpheres(unit->root->child, end);
        end[3] = -1.0f;
        ((void (*)(void)) *(s32 *)njPopMatrixExSlot)();
    }
    btlUnitSpheresValid[unit->id] = 1;
}

f32 *ModelTreeCalcSpheres(Node001184A8 *node, f32 *out) {
    f32 origin[3];

    (*(void (**)(void))njPushMatrixExSlot)();
    (*(void (**)(s32, Node001184A8 *, s32))njCnkMotionTransformXYZSlot)(0, node, 0);
    if (node->hit != 0) {
        njCalcPoint(0, node->hit->position, out);
        out += 3;
        if (node->flags & 8) {
            *out = 0.0f;
        } else {
            *out = node->hit->radius;
        }
    } else {
        origin[0] = origin[1] = origin[2] = 0.0f;
        njCalcPoint(0, origin, out);
        out += 3;
        *out = 0.0f;
    }
    out++;
    if (node->child != 0) {
        out = ModelTreeCalcSpheres(node->child, out);
    }
    njPopMatrixEx();
    if (node->next != 0) {
        out = ModelTreeCalcSpheres(node->next, out);
    }
    return out;
}

PartSphere *UnitPartPosition(u32 unit, s32 index) {
    if (unit >= 12 || btlUnits[unit].used == 0) {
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

f32 BtlUnitTop(s32 unit) {
    PartSphere *s;
    f32 top;

    if (btlUnits[unit].flying != 0) {
        return btlUnits[unit].height + 100.0f;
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
            if (top < s->y + s->radius) {
                top = s->y + s->radius;
            }
    }
}

f32 BtlUnitBottom(s32 unit) {
    PartSphere *s;
    f32 top;

    if (btlUnits[unit].flying != 0) {
        return btlUnits[unit].height;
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
            if (s->y - s->radius < top) {
                top = s->y - s->radius;
            }
    }
}

void ModelDrawHooked(Unk1187E0 *p) {
    modelNodeNumber = 0;
    njPushMatrixEx();
    njCnkMotionTransformXYZ(0, p, 0);
    DrawModelTree(p->unk2C);
    (*(s32 (**)(void))njPopMatrixExSlot)();
}

/* Draws a model tree, calling back before nodes the mark stack names. */
void DrawModelTree(Node00118848 *node) {
    if (modelNodeHook.top >= 0 && modelNodeHook.marks[modelNodeHook.top] == ++modelNodeNumber) {
        modelNodeHook.callback(node, modelNodeNumber);
        while (modelNodeHook.marks[--modelNodeHook.top] == modelNodeNumber) {
        }
    }
    (*(void (**)(void))njPushMatrixExSlot)();
    (*(void (**)(s32, Node00118848 *, s32))njCnkMotionTransformXYZSlot)(0, node, 0);
    if (node->model != NULL && !(node->flags & 8)) {
        (*(void (**)(void *))njCnkEasyDrawModelSlot)(node->model);
    }
    if (node->child != NULL) {
        DrawModelTree(node->child);
    }
    njPopMatrixEx();
    if (node->next != NULL) {
        DrawModelTree(node->next);
    }
}

void ModelMultiDrawHooked(Unk118970 *p) {
    modelNodeNumber = 0;
    njPushMatrixEx();
    (*(s32 (**)(s32, Unk118970 *, s32))njCnkMotionTransformXYZSlot)(0, p, 0);
    DrawModelTreeMulti(p->unk2C);
    (*(s32 (**)(void))njPopMatrixExSlot)();
}

/* DrawModelTree for multi-texture models. */
void DrawModelTreeMulti(Node00118848 *node) {
    if (modelNodeHook.top >= 0 && modelNodeHook.marks[modelNodeHook.top] == ++modelNodeNumber) {
        modelNodeHook.callback(node, modelNodeNumber + 0x1000);
        while (modelNodeHook.marks[--modelNodeHook.top] == modelNodeNumber) {
        }
    }
    (*(void (**)(void))njPushMatrixExSlot)();
    (*(void (**)(s32, Node00118848 *, s32))njCnkMotionTransformXYZSlot)(0, node, 0);
    if (node->model != NULL && !(node->flags & 8)) {
        (*(void (**)(void *))njCnkEasyMultiDrawModelSlot)(node->model);
    }
    if (node->child != NULL) {
        DrawModelTreeMulti(node->child);
    }
    njPopMatrixEx();
    if (node->next != NULL) {
        DrawModelTreeMulti(node->next);
    }
}
