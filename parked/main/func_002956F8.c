/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 60 */
#include "common.h"

/* volatile in delay slots */
typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;
typedef struct {
    u32 lsn;
    u32 sectors;
    void *buf;
    sceCdRMode mode;
    void *intr;
    void *pos;
} ReadBuf;

extern s32 D_003F9F40;
extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern volatile s32 D_003F9F5C;
extern volatile s32 _sceCdCbCmd;
extern sceSifClientData D_011467C0;
extern u32 D_01146840[];
extern ReadBuf D_01146900;
extern s32 D_01146C80;
s32 func_00295010(s32);
s32 sceCdNCmdDiskReady(void);
void _sceCdGenericCallback(s32 *);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);
extern char D_00400380[];

s32 func_002956F8(u32 lsn, u32 sectors, void *buf, sceCdRMode *mode) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (func_00295010(5) == 0) {
        return 0;
    }
    D_01146900.lsn = lsn;
    D_01146900.sectors = sectors;
    D_01146900.buf = buf;
    D_01146900.mode.trycount = mode->trycount;
    D_01146900.mode.spindlctrl = mode->spindlctrl;
    D_01146900.mode.datapattern = mode->datapattern;
    D_01146900.intr = D_01146840;
    D_01146900.pos = &D_01146C80;
    sceSifWriteBackDCache(&D_01146900, 0x18);
    _sceCdCbCmd = 1;
    D_003F9F5C = 1;
    if (sceSifCallRpc(&D_011467C0, 0xD, 1, &D_01146900, 0x18, NULL, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
        _sceCdCbCmd = 0;
        D_003F9F5C = 0;
        SignalSema(D_003F9F50);
        return 0;
    }
    if (D_003F9F40 > 0) {
        printf(D_00400380);
    }
    return 1;
}
