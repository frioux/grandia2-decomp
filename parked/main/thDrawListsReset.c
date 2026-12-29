/* score 135: the order the address high halves are loaded in (the buffer pointer's
   comes last on the disc). */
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
extern s32 thDrawEntryCount;
extern s32 thOpaqueEntryCount;
extern s32 thTransEntryCount;
extern s32 thModifierEntryCount;
extern u8 thPolyPool[];
extern u8 *thPolyPoolPtr;

void thDrawListsReset(void) {
    thCurrentScreenPacket = 0;
    thPolygonEntryCount = 0;
    thOpaquePolygonCount = 0;
    thTransPolygonCount = 0;
    thFrontPolygonCount = 0;
    thPolyPoolPtr = thPolyPool;
    thCurrentEasyLightPacket = 0;
    thCurrentLightPacket = 0;
    thScreenPacketCount = 0;
    thEasyLightPacketCount = 0;
    thLightPacketCount = 0;
    thLightSetPacketCount = 0;
    thColorPacketCount = 0;
    thPolyVtxBufferUsed = 0;
    thDrawEntryCount = 0;
    thOpaqueEntryCount = 0;
    thTransEntryCount = 0;
    thModifierEntryCount = 0;
}
