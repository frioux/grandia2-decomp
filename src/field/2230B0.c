#include "common.h"
#include "ninja.h"
#include "slots.h"

typedef struct {
    NJS_VECTOR head;
    NJS_VECTOR tail;
} RainDrop;

typedef struct {
    s8 active;
    f32 alpha;
} RainDropState;

typedef struct {
    s8 active;
    s8 frame;
    s8 tick;
    s8 period;
    NJS_VECTOR pos;
} RainSplash;

typedef struct {
    s32 head;
    s32 tail;
} RainColor;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} SplashVertex;

typedef struct {
    void *points;
    s32 *colors;
    void *uv;
    s32 count;
} RainLines;

typedef struct {
    s16 v[3];
    s16 pad6;
    f32 plane[3];
} RoofTriangle;

extern RainDrop *gFldRainDrops;
extern RainDropState *gFldRainDropFlags;
extern RainSplash *gFldRainSplashes;
extern s32 gFldRainVertexCount;
extern s32 gFldRainTriCount;
extern s32 gFldRainDropCount;
extern s32 gFldRainSplashCount;
extern s32 gFldRainAdditive;
extern s32 gFldRainHeadAlpha;
extern s32 gFldRainTailAlpha;
extern s32 gFldRainHeadShade;
extern s32 gFldRainTailShade;
extern s32 gFldRainShowRoofs;
extern s32 gFldRainSplashMode;
extern s32 gFldRainQuadsOn;
extern NJS_VECTOR gFldRainSplashCorners[4];
extern NJS_VECTOR *gFldRainVerts;
extern RoofTriangle *gFldRainTris;
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree(void *);
extern void FldRainDropQuadBuild(void);
extern void FldRainDraw(void);

#define DrawLines(lines, count, mode)                                                                        \
    (*(void (**)(RainLines *, s32, s32)) njDrawLine3DSlot)(lines, count, mode)
#define DrawSplash(vertices) (*(void (**)(SplashVertex *, s32)) njDrawTexture3DExSetDataSlot)(vertices, 4)

/* draws the rain, its splashes and, to test, the roofs it falls on */
void FldRainDrawAll(void) {
    RainLines lines;
    SplashVertex q[4];
    RainLines edges;
    RainColor *colors;
    RainSplash *splash;
    RoofTriangle *tri;
    NJS_VECTOR *points;
    NJS_VECTOR *vertex;
    s32 *edgeColors;
    s32 head, tail, color;
    f32 u, v;
    s32 i;
    s32 headColor, tailColor;
    f32 alpha;
    RainColor *pair;
    s32 a, b, c;

    if (gFldRainDropCount <= 0) {
        return;
    }
    head = (gFldRainHeadShade << 16) + (gFldRainHeadShade << 8) + gFldRainHeadShade;
    tail = (gFldRainTailShade << 16) + (gFldRainTailShade << 8) + gFldRainTailShade;
    colors = FieldHeapAlloc(gFldRainDropCount * 8);
    if (colors == NULL) {
        return;
    }
    for (i = 0; i < gFldRainDropCount; i++) {
        pair = &colors[i];
        headColor = head + ((s32) (gFldRainHeadAlpha * gFldRainDropFlags[i].alpha) << 24);
        tailColor = tail + ((s32) (gFldRainTailAlpha * gFldRainDropFlags[i].alpha) << 24);
        pair->head = headColor;
        pair->tail = tailColor;
    }
    lines.points = gFldRainDrops;
    lines.colors = (s32 *) colors;
    lines.uv = NULL;
    lines.count = gFldRainDropCount * 2;
    if (gFldRainAdditive == 0) {
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        DrawLines(&lines, gFldRainDropCount, 0x40);
        if (gFldRainQuadsOn == 1) {
            FldRainDraw();
        }
    } else {
        njColorBlendingMode(1, 10);
        DrawLines(&lines, gFldRainDropCount, 0x40);
        if (gFldRainQuadsOn == 1) {
            FldRainDraw();
        }
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
    FieldHeapFree(colors);
    if (gFldRainSplashMode == 0) {
        return;
    }
    if ((*(s32(**)(s32)) njSetTextureNumGSlot)(0x2001) != 1) {
        (*(s32(**)(s32)) njSetTextureNumGSlot)(0x1000);
    }
    if (gFldRainSplashMode & 2) {
        FldRainDropQuadBuild();
    }
    (*(void (**)(s32)) njDrawTexture3DExStartSlot)(1);
    for (i = 0; i < gFldRainSplashCount; i++) {
        splash = &gFldRainSplashes[i];
        if (splash->active) {
            u = (splash->frame & 3) * 0.25f;
            q[0].u = u;
            q[1].u = u;
            q[2].u = u + 0.25f;
            q[3].u = u + 0.25f;
            v = 0.25f;
            if (splash->frame < 4) {
                v = 0.0f;
            }
            color = 0x90FFFFFF - (splash->frame << 28);
            q[0].color = color;
            q[1].color = color;
            q[2].color = color;
            q[3].color = color;
            if (gFldRainSplashMode & 1) {
                q[0].x = splash->pos.x - 32.0f;
                q[0].y = splash->pos.y;
                q[0].z = splash->pos.z - 32.0f;
                q[0].v = v + 0.5f;
                q[1].x = splash->pos.x - 32.0f;
                q[1].y = splash->pos.y;
                q[1].z = splash->pos.z + 32.0f;
                q[1].v = v + 0.75f;
                q[2].x = splash->pos.x + 32.0f;
                q[2].y = splash->pos.y;
                q[2].z = splash->pos.z - 32.0f;
                q[2].v = v + 0.5f;
                q[3].x = splash->pos.x + 32.0f;
                q[3].y = splash->pos.y;
                q[3].z = splash->pos.z + 32.0f;
                q[3].v = v + 0.75f;
                DrawSplash(q);
            }
            if (gFldRainSplashMode & 2) {
                q[0].x = splash->pos.x + gFldRainSplashCorners[0].x;
                q[0].y = splash->pos.y + gFldRainSplashCorners[0].y;
                q[0].z = splash->pos.z + gFldRainSplashCorners[0].z;
                q[0].v = v;
                q[1].x = splash->pos.x + gFldRainSplashCorners[1].x;
                q[1].y = splash->pos.y + gFldRainSplashCorners[1].y;
                q[1].z = splash->pos.z + gFldRainSplashCorners[1].z;
                q[1].v = v + 0.25f;
                q[2].x = splash->pos.x + gFldRainSplashCorners[2].x;
                q[2].y = splash->pos.y + gFldRainSplashCorners[2].y;
                q[2].z = splash->pos.z + gFldRainSplashCorners[2].z;
                q[2].v = v;
                q[3].x = splash->pos.x + gFldRainSplashCorners[3].x;
                q[3].y = splash->pos.y + gFldRainSplashCorners[3].y;
                q[3].z = splash->pos.z + gFldRainSplashCorners[3].z;
                q[3].v = v + 0.25f;
                DrawSplash(q);
            }
        }
    }
    (*(void (**)(void)) njDrawTexture3DExEndSlot)();
    if (gFldRainShowRoofs == 0) {
        return;
    }
    points = FieldHeapAlloc(4 * sizeof(NJS_VECTOR));
    edgeColors = FieldHeapAlloc(4 * sizeof(s32));
    if (points == NULL || edgeColors == NULL) {
        if (points != NULL) {
            FieldHeapFree(points);
        }
        if (edgeColors != NULL) {
            FieldHeapFree(edgeColors);
        }
        return;
    }
    edges.points = points;
    edges.colors = edgeColors;
    edges.uv = NULL;
    edges.count = 4;
    for (i = 0; i < 4; i++) {
        edgeColors[i] = 0xFF808080;
    }
    for (i = 0; i < gFldRainTriCount; i++) {
        tri = (RoofTriangle *) (i * sizeof(RoofTriangle) + (s32) gFldRainTris);
        a = tri->v[0];
        b = tri->v[1];
        c = tri->v[2];
        if (a >= gFldRainVertexCount || b >= gFldRainVertexCount || c >= gFldRainVertexCount) {
            break;
        }
        points[0].x = gFldRainVerts[a].x;
        points[0].y = gFldRainVerts[a].y + 1.0f;
        points[0].z = gFldRainVerts[a].z;
        points[1].x = gFldRainVerts[b].x;
        points[1].y = gFldRainVerts[b].y + 1.0f;
        points[1].z = gFldRainVerts[b].z;
        points[2].x = gFldRainVerts[c].x;
        points[2].y = gFldRainVerts[c].y + 1.0f;
        points[2].z = gFldRainVerts[c].z;
        points[3].x = points[0].x;
        points[3].y = points[0].y;
        points[3].z = points[0].z;
        DrawLines(&edges, 3, 2);
    }
    FieldHeapFree(edgeColors);
    FieldHeapFree(points);
}
