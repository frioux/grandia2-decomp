/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef void (*sceSifCmdHandler)(void *pkt, void *data);
typedef struct sceSifCmdHandlerData {
      sceSifCmdHandler handler;
      void *harg;
} sceSifCmdHandlerData;
typedef struct sceSifCmdCtrl {
      void *pktbuf;
      void *cmdbuf;
      void *iopbuf;
      sceSifCmdHandlerData *sys_cmd_handlers;
      u32 nr_sys_handlers;
      sceSifCmdHandlerData *usr_cmd_handlers;
      u32 nr_usr_handlers;
      s32 *sregs;
} sceSifCmdCtrl;
extern sceSifCmdCtrl D_01149E98;
s32 func_002A6E48(s32 arg0, s32 arg1) {
    s32 old;
    old = (s32)D_01149E98.sys_cmd_handlers;
    D_01149E98.sys_cmd_handlers = (sceSifCmdHandlerData *)arg0;
    D_01149E98.nr_sys_handlers = arg1;
    return old;
}
