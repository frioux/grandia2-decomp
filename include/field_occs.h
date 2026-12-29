/*
 * Map scripts ("OCCs"): small command lists that start and wait for the
 * object controls of field_occ.h.
 */
#ifndef FIELD_OCCS_H
#define FIELD_OCCS_H

#include "field_occ.h"

#define OCCS_CMD_NONE 0
#define OCCS_CMD_WAIT 1             /* arg frames */
#define OCCS_CMD_WAIT_OCC 2         /* until occasion arg is done */
#define OCCS_CMD_WAIT_WOKEN 3       /* until the one command arg woke is done */
#define OCCS_CMD_FACE_AREA 4        /* turn the leader to the area */
#define OCCS_CMD_WAKE_OCC 0x101
#define OCCS_CMD_WAKE_OCCS 0x102

typedef struct OccsCmd {
    s16 op;                 /* OCCS_CMD_* */
    s16 arg;
} OccsCmd;

#define OCCS_STATE_ASLEEP 0
#define OCCS_STATE_WOKEN 1
#define OCCS_STATE_RUNNING 2

/* OccsEntry.flags; the rest are OCC_FLAG_* */
#define OCCS_FLAG_EXCLUSIVE 4       /* not while another such one runs */

typedef struct OccsEntry {
    s8 state;               /* OCCS_STATE_* */
    s8 idx;                 /* the command being run */
    s16 id;
    u16 timer;
    u16 flags;              /* OCC_FLAG_* and OCCS_FLAG_* */
    s16 areaId;
    OccCond cond;
    OccsCmd cmds[32];
} OccsEntry;

typedef struct OccsTable {
    s32 count;
    OccsEntry *items;
} OccsTable;

extern OccsTable *occsTable;

OccsEntry *OccsFindById(s32 id);
s32 OccCondCheck(OccCond *cond);
void OccsAlloc(s32 count);
void OccsWake(s16 index);
void OccsStopLoop(s16 index);
void OccsSleep(s16 index);
void OccsWakeById(s16 id);

#endif
