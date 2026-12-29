#ifndef FIELD_EVTAREA_H
#define FIELD_EVTAREA_H

#include "common.h"

/* Event areas: the boxes, capsules and cylinders of a map that do something
 * when something is inside them. */

typedef struct EvtAreaLink {
    u8 pad0[8];
    f32 pos[3];                 /* the area moves with it */
} EvtAreaLink;

/* a fence from a to b */
typedef struct EvtAreaCapsule {
    f32 a[3];
    f32 b[3];
    f32 height;
} EvtAreaCapsule;

typedef struct EvtArea {
    s16 unk0;                   /* 0x10 as loaded; never read */
    s16 id;
    s8 state;
    s8 target;
    s8 shape;                   /* 0 box, 1 capsule, 2 cylinder, 3 only the sphere test */
    u8 flags;                   /* 1 enabled, 4 rotated, 8 scaled */
    s8 mode;
    u8 chk;
    s8 unkA;                    /* from the record's attribute; never read */
    s8 result;
    EvtAreaLink *link;
    u16 start;
    s16 count;
    f32 pos[3];
    f32 move[3];               /* the last step of pos */
    f32 ofs[3];
    s32 rot[3];
    f32 scale[3];
    f32 radius;                 /* of the sphere around the shape */
    union {
        f32 box[7];
        EvtAreaCapsule capsule;
        struct {
            f32 ofs[3];
            f32 radius;
            f32 height;
        } cylinder;
    } shapeData;
} EvtArea;

/* the areas near a move, gathered for it */
typedef struct EvtAreaList {
    s32 count;
    EvtArea *items[1];
} EvtAreaList;

extern EvtAreaList *gEvtAreaNearList;

typedef struct EvtAreaTable {
    s32 count;
    EvtArea *areas;
} EvtAreaTable;

extern EvtAreaTable *evtAreas;
extern s32 evtAreaUse;          /* which table is in use */

s32 EvtAreaGetCount(void);
EvtArea *EvtAreaGet(s32 index);
EvtArea *EvtAreaFindById(s32 id);
s32 EvtAreaHitTest(f32 *pos, EvtArea *area, f32 radius);
s32 EvtAreaHitBox(f32 *pos, f32 radius, EvtArea *area);
s32 EvtAreaHitCapsule(f32 *pos, f32 radius, EvtArea *area);
s32 EvtAreaHitCylinder(f32 *pos, f32 radius, EvtArea *area);
s32 EvtAreaDebugDraw(EvtArea *area);

#endif
