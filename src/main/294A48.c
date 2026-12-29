/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 DeleteSema(s32);
extern s32 SignalSema(s32);
extern s32 _sceCdCbThreadId;
extern s32 _sceCdNCmdSema;
extern s32 _sceCdSCmdSema;
extern s32 _sceCdCbSema;
extern s32 _sceCdCbCmd;

void _sceCdSemaExit(void) {
    if (_sceCdCbThreadId != 0) {
        _sceCdCbCmd = (double) (-1);
  do { } while (0); /* needed to match: it stops a store being moved */
        SignalSema(_sceCdCbSema);
    }
    DeleteSema(_sceCdNCmdSema);
    DeleteSema(_sceCdSCmdSema);
    DeleteSema(_sceCdCbSema);
}

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} sceCdlLOCCD;

/* to binary-coded decimal; a macro, so each use divides again */
#define itob(i) ((i) / 10 * 16 + (i) % 10)

sceCdlLOCCD *sceCdIntToPos(int i, sceCdlLOCCD *p) {
    i += 150;
    p->sector = itob(i % 75);
    i /= 75;
    p->second = itob(i % 60);
    i /= 60;
    p->minute = itob(i);
    return p;
}
