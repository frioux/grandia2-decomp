/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

struct ScePadData;
struct ScePadData *_scePadGetDmaStr(s32, s32);
s32 scePadInfoComb(s32, s32, s32, s32);

typedef struct ScePadData {
    u8 data[32];
    u32 actDirData[2];
    u32 actAlignData[2];
    u8 actData[32];
    u16 modeTable[4];
    s32 frame;
    u32 findPadRetries;
    s32 length;
    u8 modeConfig;
    u8 modeCurId;
    u8 model;
    u8 buttonDataReady;
    u8 nrOfModes;
    u8 modeCurOffs;
    u8 nrOfActuators;
    u8 numActComb;
    u8 val_c6;
    u8 mode;
    u8 lock;
    u8 actDirSize;
    u8 state;
    u8 reqState;
    u8 currentTask;
    u8 runTask;
    u8 stat70bit;
    u8 pad75[11];
} ScePadData;

typedef struct ScePadActBuf {
    s32 count;
    s32 unk4;
    s32 unk8;
    u8 data[6];
    u8 pad12[0xE];
} ScePadActBuf;

typedef struct ScePadPort {
    ScePadData *padArea;
    ScePadActBuf *actBuf;
    u8 *iopAddr;
    s32 dmaId;
    s32 open;
    s32 unk14;
    s32 unk18;
} ScePadPort;
extern ScePadPort _scePadPortTable[2][4];
typedef struct {
    u8 pad0[0x40];
    u8 e[9][4];
    u8 f64;
    u8 pad65[0x6B - 0x65];
    u8 f6B;
    u8 pad6C[0x72 - 0x6C];
    u8 f72;
} Info;
s32 scePadInfoComb(s32 arg0, s32 arg1, s32 idx, s32 kind) {
    Info *p;

    if (_scePadPortTable[arg0][arg1].open == 0) {
        return 0;
    }
    p = _scePadGetDmaStr(arg0, arg1);
    if (p->f72 != 1) {
        return 0;
    }
    if (p->f64 < 2) {
        return 0;
    }
    if (idx == -1) {
        return p->f6B;
    }
    if (idx >= p->f6B) {
        return 0;
    }
    switch (kind) {
    case -1:
        return p->e[idx][0];
    case 0:
        return p->e[idx][1];
    case 1:
        return p->e[idx][2];
    case 2:
        return p->e[idx][3];
    }
    return 0;
}
