/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 1350 */
#include "common.h"

typedef struct  {
    s16 lbn;
} sceCdRChain;
typedef struct  {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct  {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;
extern s32 _sceCdDebug;
extern s32 _sceCdNCmdSema;
extern volatile s32 _sceCdNCmdBusy;
extern volatile s32 _sceCdCbCmd;
extern sceSifClientData _sceCdNCmdClient;
extern u32 D_01146940[];
extern s32 _sceCdReadPos;

s32 _sceCdCheckNCmd(s32);
s32 sceCdNCmdDiskReady();
void _sceCdGenericCallback(s32 *);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);
extern char D_00400308[];
extern char D_00400320[];
extern char D_00400338[];
extern char D_00400368[];
extern char D_00400380[];

s32 sceCdReadChain(sceCdRChain *tag, sceCdRMode *mode) {
    s32 i;
    s32 j;
    s32 n;
    s32 ss;
    s32 temp_new;
    if (sceCdNCmdDiskReady(j) == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(3) == 0) {
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(D_00400308);
    }
    temp_new = tag->lbn;
    for (i = 0; temp_new != 0xFFFFFFFF;) {
        i++;
        D_01146940[i] = temp_new;
        tag = (sceCdRChain *) (((u32 *) tag) + 1);
        do {
            if (i >= 0xC0) {
                break;
            }
        }
        while (0);
    }
    n = (i / 3) * 3;
    D_01146940[n] = 0xFFFFFFFF;
    D_01146940[n + 1] = 0xFFFFFFFF;
    D_01146940[n + 2] = 0xFFFFFFFF;
    ((u8 *) D_01146940)[0x30C] = mode->trycount;
    ((u8 *) D_01146940)[0x30D] = mode->spindlctrl;
    ((u8 *) D_01146940)[0x30E] = mode->datapattern;
    D_01146940[0xC4] = (u32) (&_sceCdReadPos);
    switch (mode->datapattern) {
        do {
        }
        while (0);
        case 0:
            while (0) {
            ss = 0x800;
        }
            break;
        case 1:
            ss = 0x918;
            break;
            do {
        }
        while (0);
        case 2:
            ss = 0x924;
            break;
    }
    _sceCdReadPos = 0;
    if (_sceCdDebug > 0) {
        printf(D_00400320);
    }
    for (j = 1; j < n; j += 3) {
        if (!(D_01146940[j + 1] & 1)) {
            if (_sceCdDebug > 0) {
                printf(D_00400338, D_01146940[j + 1], D_01146940[j] * ss);
            }
            sceSifWriteBackDCache((void *) D_01146940[j + 1], D_01146940[j] * ss);
        }
    }
    sceSifWriteBackDCache(D_01146940, 0x18);
    sceSifWriteBackDCache(&_sceCdReadPos, 4);
    if (_sceCdDebug > 0) {
        printf(D_00400368);
    }
    _sceCdCbCmd = 1;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 0xF, 1, D_01146940, 0x314, (void *) 0, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
        _sceCdCbCmd = 0;
        do {
        }
        while (0);
        _sceCdNCmdBusy = 0;
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(D_00400380);
    }
    return 1;
}
