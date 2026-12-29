/* The areas of the map that characters are tenants of. */
#ifndef FIELD_TENANT_H
#define FIELD_TENANT_H

#include "common.h"
#include "field_trail.h"

struct FldMoveCmd;
#include "field_party.h"

typedef struct ChrTenantArea {
    u8 unk0[0x68];
} ChrTenantArea;

typedef struct ChrTenantAreaTable {
    s32 count;
    ChrTenantArea *areas;
} ChrTenantAreaTable;

extern ChrTenantAreaTable *chrTenantAreas;

/* The tenant's record in the map. */
typedef struct TenantRecord {
    u8 unk0[0x2];
    s16 range;      /* how far it sees */
    s16 fov;        /* and how wide, in degrees */
    u8 unk6;
    u8 senses;      /* TENANT_SENSE_* */
    s16 flagId;     /* the scenario flag that keeps it hidden */
    s16 soundBase;  /* frames between its sounds */
    s16 soundRange; /* and up to how many more, at random */
    s16 sound;
    s16 alertSound; /* made when the leader is seen */
    s16 soundTimer;
} TenantRecord;

#define TENANT_SENSE_HEARING 1
#define TENANT_SENSE_SIGHT 4

/* An area a tenant can be in, its middle and the six places of its beat; a
 * place at the origin is not used. */
typedef struct TenantPlaces {
    u8 unk0[0x2];
    s16 count;      /* how many places the beat has */
    f32 x0, z0, x1, z1;
    f32 center[3];
    struct {
        f32 x, y, z;
    } p[6];
} TenantPlaces;

/* The motions of one way of behaving, by the AI's state. */
typedef struct TenantMotionSet {
    s32 motion[5];
} TenantMotionSet;

/* A townsperson. */
typedef struct TenantChr {
    u8 unk0[0x2];
    s16 no;
    u16 aiState;
    u16 aiFlags;
    s16 flags;
    u16 flags2;      /* the flags put aside while a command runs */
    FieldActorModel *model;
    u8 unk10[0x4];
    f32 speed;
    f32 vel[3];
    s32 dir;          /* 0x10000 is a turn */
    f32 unk28[3];
    s32 turnStep;
    f32 from[3];
    s8 style;         /* which of the motion sets */
    s8 state;         /* which command is under way */
    s8 opDone;
    u8 unk47[0x1];
    s16 wait;         /* frames left of the command */
    s16 message;     /* the occasion it starts when spoken to */
    TenantRecord *record; /* a TenantLine for one that leads followers */
    TenantMotionSet motionSets[4];
    TenantPlaces *places[4]; /* one for each area it can be put in */
    f32 radius;
    void *area;       /* the floor under it */
    struct FldMoveCmd *moves; /* the move commands it is under */
} TenantChr;

/* A follower in a line of tenants. */
typedef struct TenantLink {
    u8 unk0[0x2];
    u8 speed;        /* 1 closing up, 2 dropping back */
    u8 unk3;
    u8 used;
    s8 gap;          /* how many points of the trail behind the one before */
    u8 unk6[0x2];
    FieldActorModel *model;
    s16 moveCmd;
    u8 unkE[0x2];
} TenantLink;

/* What a tenant with flags 0x10 has in place of a record. */
typedef struct TenantLine {
    u8 unk0[0x7];
    s8 flags;        /* 8 keeps the gaps, 0x10 springs */
    u8 unk8[0xC];
    TenantLink link[4];
    ChrTrail *trail;
} TenantLine;

typedef struct ChrTenantList {
    s32 count;
    TenantChr *chr;
} ChrTenantList;

extern ChrTenantList *chrTenants;

/* One command of a tenant's walking track. */
typedef struct ChrTenantOp {
    s16 op;
    s16 arg1;
    s16 arg2;
} ChrTenantOp;

typedef struct ChrTenantTrack {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    ChrTenantOp ops[32];
} ChrTenantTrack;

typedef struct ChrTenantTrackPool {
    s32 count;
    ChrTenantTrack *tracks;
} ChrTenantTrackPool;

extern ChrTenantTrackPool *chrTenantTracks;

/* the models the tenants of a map are built from */
typedef struct ChrTenantModelSetList {
    s32 count;
    u8 sets[1][0x58];
} ChrTenantModelSetList;

extern ChrTenantModelSetList *gChrTenantModelSets;

/* where the tenants' trails are handed out from */
typedef struct ChrTrailPool {
    u8 *base;
    u8 *next;
    u8 *end;
} ChrTrailPool;

extern ChrTrailPool gChrTrailPool;

void ChrTenantAreaAlloc(s32 count);
ChrTenantArea *ChrTenantAreaGet(s32 index);
s32 ChrTenantAreaSetUsed(u32 count);

#endif
