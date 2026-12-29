#include "common.h"

typedef struct {
    u8 pad[0x44];
} Entry;

extern Entry *njTexMemList;
extern void __th_PolygonEntry(Entry *, s32, s32, s32, s32);

void njDrawTextureNum(s32 a, s32 b, s32 index, s32 c) {
    __th_PolygonEntry(&njTexMemList[index], 2, a, b, c != 0 ? 2 : 0);
}
