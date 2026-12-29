#include "common.h"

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
extern s32 D_844E90;
extern s32 D_844F58;
extern s32 D_8458B8;
extern s32 thTransEntries;
extern s32 thOpaquePolygonCount;
extern s32 thTransPolygonCount;
extern s32 thTransEntryCount;
extern s32 thFrontPolygonCount;

void thDrawFrame(void) {
    s32 temp_a1;
    thDrawFrameStart();
    thOpaqueEntriesDraw();
    temp_a1 = thOpaquePolygonCount;
    if (temp_a1 != 0) {
        thPolygonEntriesDraw(&D_844E90, temp_a1);
    }
    thModifierEntriesDraw();
    thTransEntriesSort();
    thPolygonEntriesSort(&D_844F58, thTransPolygonCount);
    thTransDraw(&thTransEntries, thTransEntryCount, &D_844F58, thTransPolygonCount);
    thPolygonEntriesDraw(&D_8458B8, thFrontPolygonCount);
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
