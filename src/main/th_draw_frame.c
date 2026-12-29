/* The renderer: drawing a frame. */
#include "th_render.h"

/* a texture's record, with what thTexWidth and thTexHeight read */
typedef struct {
    u8 unk0[0x18];
    u32 surface[1];
} TexRecord;

extern void thDrawFrameStart(void);
extern void thOpaqueEntriesDraw(void);
extern void thModifierEntriesDraw(void);
extern void thTransEntriesSort(void);
extern void thPolygonEntriesDraw(ThPolygonEntry **polygons, s32 count);
extern void thTransDraw(ThDrawEntry **entries, s32 entryCount, ThPolygonEntry **polygons, s32 polygonCount);
extern void thPolygonEntriesSort(ThPolygonEntry **polygons, s32 count);
extern void thDrawListsReset(void);
extern void thModelCacheUpdate(void);
extern void thDrawFade(void);
extern void gsMemUpdate(void);
extern void thTexResetBound(void);
extern void thDrawInit(void);
extern void thTexInit(void);
extern u32 thTexWidth(u32 *surface);
extern u32 thTexHeight(u32 *surface);
extern void (*thDrawFrameCallback)(void);
extern s32 thPolygonSortEnabled;
extern s32 thPolygonEntrySeq;
extern ThPolygonEntry *thOpaquePolygonList[];
extern ThPolygonEntry *thTransPolygonList[];
extern ThPolygonEntry *thFrontPolygonList[];
extern ThDrawEntry *thTransEntries[];
extern s32 thOpaquePolygonCount;
extern s32 thTransPolygonCount;
extern s32 thTransEntryCount;
extern s32 thFrontPolygonCount;
extern s32 njFadeEnabled;
extern f32 thFadeAlpha;
extern s32 D_002E7158;
extern s32 njPolygonCullingMode;
extern s32 njCheapShadowSet;
extern s32 njFogEnabled;
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;

/* Draw everything queued, then empty the queues. */
void thDrawFrame(void) {
    thDrawFrameStart();
    thOpaqueEntriesDraw();
    if (thOpaquePolygonCount != 0) {
        thPolygonEntriesDraw(thOpaquePolygonList, thOpaquePolygonCount);
    }
    thModifierEntriesDraw();
    thTransEntriesSort();
    thPolygonEntriesSort(thTransPolygonList, thTransPolygonCount);
    thTransDraw(thTransEntries, thTransEntryCount, thTransPolygonList, thTransPolygonCount);
    thPolygonEntriesDraw(thFrontPolygonList, thFrontPolygonCount);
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

/* Reset the drawing settings and set up the pools and textures. */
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
void thPolygonInsetUV(TexRecord *texture, NJS_TEXTURE_VTX *corners, s32 count) {
    f32 umin, umax, vmin, vmax;
    f32 du, dv;
    f32 width;
    f32 height;
    s32 i;

    if (texture != 0) {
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
        width = thTexWidth(texture->surface);
        height = thTexHeight(texture->surface);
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
