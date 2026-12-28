/*
 * Map scripts ("OCCs"): small command lists that start and wait for the
 * object controls of field_occ.h.
 */
#ifndef FIELD_OCCS_H
#define FIELD_OCCS_H

#include "field_occ.h"

typedef struct OccsCmd {
    s16 op;                 /* 1 wait frames, 2 and 3 wait for a control, 4
                               face the area, 0x101 wake a control, 0x102
                               wake a script */
    s16 arg;
} OccsCmd;

typedef struct OccsEntry {
    s8 state;
    s8 idx;                 /* the command being run */
    s16 id;
    u16 timer;
    u16 flags;              /* 1 loops, 2 has a condition, 4 exclusive, 0x10
                               running, 0x20 stop looping, 0x80 condition seen */
    s16 areaId;
    OccCond cond;
    OccsCmd cmds[32];
} OccsEntry;

typedef struct OccsTable {
    s32 count;
    OccsEntry *items;
} OccsTable;

extern OccsTable *D_0023934C;

OccsEntry *OccsFindById(s32 id);
s32 OccCondCheck(OccCond *cond);
void OccsAlloc(s32 count);
void OccsWake(s16 index);
void OccsStopLoop(s16 index);
void OccsSleep(s16 index);
void OccsWakeById(s16 id);

#endif
