/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"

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
extern sceSifCmdCtrl _sceSifCmdData;
s32 sceSifSetSysCmdBuffer(s32 arg0, s32 arg1) {
    s32 old;
    old = (s32)_sceSifCmdData.sys_cmd_handlers;
    _sceSifCmdData.sys_cmd_handlers = (sceSifCmdHandlerData *)arg0;
    _sceSifCmdData.nr_sys_handlers = arg1;
    return old;
}
