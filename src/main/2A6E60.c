#include "common.h"

typedef void (*sceSifCmdHandler)(void *pkt, void *data);

typedef struct sceSifCmdHandlerData {
    sceSifCmdHandler handler;
    void *harg;
} sceSifCmdHandlerData;
extern sceSifCmdHandlerData *D_01149EA4;
extern sceSifCmdHandlerData *D_01149EAC;
void func_002A6E60(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 < 0) {
        D_01149EA4[arg0].handler = (sceSifCmdHandler)arg1;
        D_01149EA4[arg0].harg = (void *)arg2;
    } else {
        D_01149EAC[arg0].handler = (sceSifCmdHandler)arg1;
        D_01149EAC[arg0].harg = (void *)arg2;
    }
}
