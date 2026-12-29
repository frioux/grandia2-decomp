/* The renderer: drawing a frame. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Corner;

typedef struct {
    u8 unk0[0x18];
    u32 image[1];
} Sheet;

extern void thDrawFrameStart();
extern void thOpaqueEntriesDraw();
extern void thModifierEntriesDraw();
extern void thTransEntriesSort();
extern void thPolygonEntriesDraw(s32 *, s32);
extern void thTransDraw(s32 *, s32, s32 *, s32);
extern void thPolygonEntriesSort(s32 *, s32);
extern void thDrawListsReset();
extern void thModelCacheUpdate();
extern void thDrawFade();
extern void gsMemUpdate();
extern void thTexResetBound();
extern s32 njFadeEnabled;
extern s32 thPolygonSortEnabled;
extern s32 (*thDrawFrameCallback)();
extern s32 thPolygonEntrySeq;
extern s32 thOpaquePolygonList;
extern s32 thTransPolygonList;
extern s32 thFrontPolygonList;
extern s32 thTransEntries;
extern s32 thOpaquePolygonCount;
extern s32 thTransPolygonCount;
extern s32 thTransEntryCount;
extern s32 thFrontPolygonCount;
extern void thDrawInit(void);
extern void thTexInit(void);
extern f32 thFadeAlpha;
extern s32 D_002E7158;
extern s32 njPolygonCullingMode;
extern s32 njCheapShadowSet;
extern s32 njFogEnabled;
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern u32 thTexWidth(u32 *);
extern u32 thTexHeight(u32 *);

void thDrawFrame(void) {
    s32 temp_a1;
    thDrawFrameStart();
    thOpaqueEntriesDraw();
    temp_a1 = thOpaquePolygonCount;
    if (temp_a1 != 0) {
        thPolygonEntriesDraw(&thOpaquePolygonList, temp_a1);
    }
    thModifierEntriesDraw();
    thTransEntriesSort();
    thPolygonEntriesSort(&thTransPolygonList, thTransPolygonCount);
    thTransDraw(&thTransEntries, thTransEntryCount, &thTransPolygonList, thTransPolygonCount);
    thPolygonEntriesDraw(&thFrontPolygonList, thFrontPolygonCount);
    if (njFadeEnabled != 0) {
        thDrawFade();
    }
    thPolygonSortEnabled = 1;
    thPolygonEntrySeq = 0;
    gsMemUpdate();
    thTexResetBound();
    if (thDrawFrameCallback != 0) {
        thDrawFrameCallback();
    }
    thModelCacheUpdate();
    thDrawListsReset();
}

void thDrawSystemInit(void) {
    thDrawInit();
    D_002E7158 = 0;
    njPolygonCullingMode = 0;
    njCheapShadowSet = 0;
    njFogEnabled = 0;
    njFadeEnabled = 0;
    thFadeAlpha = 1.0f;
    njDisplayOffsetX = 0;
    njDisplayOffsetY = 0;
    thTexInit();
}

/* Pull a polygon's outermost texture coordinates half a texel inwards. */
void thPolygonInsetUV(Sheet *sheet, Corner *corners, s32 count) {
    f32 umin, umax, vmin, vmax;
    f32 du, dv;
    f32 width;
    f32 height;
    s32 i;

    if (sheet != 0) {
        umin = 1.0f;
        vmin = 1.0f;
        umax = 0.0f;
        vmax = 0.0f;
        for (i = 0; i < count; i++) {
            if (corners[i].u < umin) {
                umin = corners[i].u;
            } else if (umax < corners[i].u) {
                umax = corners[i].u;
            }
            if (corners[i].v < vmin) {
                vmin = corners[i].v;
            } else if (vmax < corners[i].v) {
                vmax = corners[i].v;
            }
        }
        width = thTexWidth(sheet->image);
        height = thTexHeight(sheet->image);
        du = 0.5f / width;
        dv = 0.5f / height;
        for (i = 0; i < count; i++) {
            if (corners[i].u == umin) {
                corners[i].u += du;
            } else if (corners[i].u == umax) {
                corners[i].u -= du;
            }
            if (corners[i].v == vmin) {
                corners[i].v += dv;
            } else if (corners[i].v == vmax) {
                corners[i].v -= dv;
            }
        }
    }
}
