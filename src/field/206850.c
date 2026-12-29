#include "common.h"

extern s32 gFieldIniStartMap;
extern s32 gFieldIniStartPoint;
extern s8 gFieldIniPartyMembers;

s32 FieldIniStartMapGet(void) {
    return gFieldIniStartMap;
}

s32 FieldIniStartPointGet(void) {
    return gFieldIniStartPoint;
}

s8 FieldIniPartyMemberGet(s32 arg0) {
    return *(arg0 + (&gFieldIniPartyMembers));
}
