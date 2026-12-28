#include "common.h"

typedef void (*sceSifCmdHandler)(void *pkt, void *data);

typedef struct sceSifCmdHandlerData {
    sceSifCmdHandler handler;
    void *harg;
} sceSifCmdHandlerData;
extern sceSifCmdHandlerData *D_01149EA4;
extern sceSifCmdHandlerData *D_01149EAC;
void func_002A6E90(s32 arg0) {
    if (arg0 < 0) {
        D_01149EA4[arg0].handler = 0;
    } else {
        D_01149EAC[arg0].handler = 0;
    }
}
