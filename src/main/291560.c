#include "common.h"
/* G: 8 */

typedef struct {
    u64 lo, hi;
} Q;

Q *dbgCursorPacketEnd(Q *p) {
    p->lo = 0x1000000000008000;
    p->hi = 0xE;
    return p + 1;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} S;
extern S dbgPointer;
extern s32 dbgCursorPacket;
extern s32 dbgCursorTbp;
extern s32 dbgCursorCbp;
extern s32 dbgPointerMaxX;
extern s32 dbgPointerMaxY;
extern void dbgCursorLoad(void);
extern void dbgPointerRead(u8 *);
extern void dbgCursorPut(s16, s16);

s32 dbgPointerUpdate(u8 *p) {
    dbgPointerRead(p);
    dbgCursorPacket = (s32)p;
    if (dbgPointer.unk6 != 0) {
        dbgCursorPut(dbgPointer.unk0, dbgPointer.unk2);
    }
    dbgCursorPacket = (s32)dbgCursorPacketEnd((Q *)dbgCursorPacket);
    return (dbgCursorPacket - (s32)p) >> 4;
}

void dbgPointerInit(s32 a, s32 b, s32 c, s32 d) {
    dbgPointer.unk0 = 0;
    dbgPointer.unk6 = 1;
    dbgPointer.unk2 = 0;
    dbgPointer.unk4 = 0;
    dbgPointer.unkA = 0;
    dbgPointer.unkC = 0;
    dbgCursorTbp = c;
    dbgCursorCbp = d;
    dbgCursorLoad();
    dbgPointerMaxX = a;
    dbgPointerMaxY = b;
}
