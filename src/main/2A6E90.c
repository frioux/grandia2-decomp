/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef void (*sceSifCmdHandler)(void *pkt, void *data);

typedef struct sceSifCmdHandlerData {
    sceSifCmdHandler handler;
    void *harg;
} sceSifCmdHandlerData;
extern sceSifCmdHandlerData *_sceSifCmdDataSysHandlers;
extern sceSifCmdHandlerData *_sceSifCmdDataUsrHandlers;
void sceSifRemoveCmdHandler(s32 arg0) {
    if (arg0 < 0) {
        _sceSifCmdDataSysHandlers[arg0].handler = 0;
    } else {
        _sceSifCmdDataUsrHandlers[arg0].handler = 0;
    }
}
