/* levers best, score 45. */
#include "common.h"

extern s32 thCurrentScreenPacket;
extern s32 thPolygonEntryCount;
extern s32 thOpaquePolygonCount;
extern s32 thTransPolygonCount;
extern s32 thFrontPolygonCount;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern s32 thScreenPacketCount;
extern s32 thEasyLightPacketCount;
extern s32 thLightPacketCount;
extern s32 thLightSetPacketCount;
extern s32 thColorPacketCount;
extern s32 thPolyVtxBufferUsed;
extern s32 D_00B8FFEC;
extern s32 thOpaqueEntryCount;
extern s32 thTransEntryCount;
extern s32 thModifierEntryCount;
extern u8 thPolyPool[];
extern u8 *thPolyPoolPtr;

void thDrawListsReset(void) {
    int new_var;
    int new_var2;
    thCurrentScreenPacket = 0;
    thPolygonEntryCount = 0;
    thOpaquePolygonCount = 0;
    thTransPolygonCount = 0;
    thFrontPolygonCount = 0;
    thPolyPoolPtr = thPolyPool;
    thCurrentLightPacket = 0;
    new_var = new_var2;
    thScreenPacketCount = 0;
    thEasyLightPacketCount = 0;
    thLightPacketCount = 0;
    thLightSetPacketCount = 0;
    thColorPacketCount = 0;
    thPolyVtxBufferUsed = 0;
    new_var2 = 0;
    D_00B8FFEC = new_var2;
    thOpaqueEntryCount = new_var2;
    thTransEntryCount = new_var2;
    thCurrentEasyLightPacket = 0;
    thModifierEntryCount = new_var;
}
