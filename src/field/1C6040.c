#include "common.h"

extern void MenuFreeTextures();
extern void FieldHeapFree();
extern s8 gTextEdgeStyle;
extern s32 gAreaMapLinks;
extern s8 gFieldAreaMapOpen;
extern s32 gAreaMapShown;
extern s32 gAreaMapWork;
extern s32 gAreaMapPlaceOpen;
extern s32 gAreaMapPlaceList;

void AreaMapClose(void) {
    gAreaMapShown = 0;
    gFieldAreaMapOpen = 0;
    gTextEdgeStyle = 0;
    FieldHeapFree(gAreaMapWork);
    FieldHeapFree(gAreaMapPlaceOpen);
    FieldHeapFree(gAreaMapPlaceList);
    FieldHeapFree(gAreaMapLinks);
    MenuFreeTextures(1);
}
