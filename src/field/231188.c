#include "common.h"

extern void LaneGameQuadDraw(s32 *);
extern void DbgDrawTwoDigits(s32, s32, s16, s32);
extern s16 gLaneGameLevel;
extern s32 gLaneGameGoalByLevel;
extern s32 gLaneGameQuads;
extern s16 gLaneGameSecondsLeft[];
extern s16 gLaneGameScore[];

void func_00231188(void) {
}

void LaneGameDrawScore(void) {
    LaneGameQuadDraw(&gLaneGameQuads);
    DbgDrawTwoDigits(0x34, 0x4C, gLaneGameSecondsLeft[0], 0);
    LaneGameQuadDraw((s32 *) (((u8 *) (&gLaneGameQuads)) + 0x28));
    DbgDrawTwoDigits(0x1D6, 0x17A, gLaneGameScore[0], 1);
    LaneGameQuadDraw((s32 *) (((u8 *) (&gLaneGameQuads)) + 0xA0));
    DbgDrawTwoDigits(0x224, 0x19A, *((s32 *) ((gLaneGameLevel * 2) + ((u8 *) (&gLaneGameGoalByLevel)))), 2);
}
