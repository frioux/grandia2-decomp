/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

struct ScePadData;
struct ScePadData *_scePadGetDmaStr(s32, s32);
u8 scePadGetState(s32, s32);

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
u8 scePadGetState(s32 arg0, s32 arg1) {
    ScePadData *p;

    if (_scePadPortTable[arg0][arg1].open == 0) {
        return 0x63;
    }
    p = _scePadGetDmaStr(arg0, arg1);
    if (p->state == 6) {
        if (p->reqState == 2) {
            return 5;
        }
    }
    return p->state;
}
