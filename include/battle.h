/* Types, globals and calls of BATTLE.BIN shared by its files. */
#ifndef BATTLE_H
#define BATTLE_H

#include "common.h"

/* Calls into the main executable go through its tables (docs/binaries.md);
 * each name is the function the slot points to. */
#define mFree (*(void (**)(void *))0x1008AC)
#define mSdPlay (*(void (**)(void *))0x102238)
#define mSdPlayAt (*(void (**)(void *))0x10223C)
#define mSdStop (*(void (**)(s32))0x102240)
#define mSdSetVolume (*(void (**)(void *))0x10221C)
#define mSdGetStatus (*(void (**)(s32, void *))0x10222C)
#define mSdPlayStream (*(void (**)(void *))0x102220)
#define mSdLoadBank (*(void (**)(void *))0x102248)

#endif
