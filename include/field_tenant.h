/* The tenants of a map: its townspeople and monsters, the areas they keep to
 * and the scripts they run. */
#ifndef FIELD_TENANT_H
#define FIELD_TENANT_H

#include "common.h"
#include "field_party.h"

/* The part of the map a tenant keeps to. */
typedef struct ChrTenantArea {
    u16 id;
    s16 motion;
    f32 box[4];         /* x0, z0, x1, z1 */
    f32 home[3];
    f32 points[6][3];   /* the places of a beat; one at the origin is not used */
} ChrTenantArea;

typedef struct ChrTenantAreaTable {
    s32 count;
    ChrTenantArea *areas;
} ChrTenantAreaTable;

extern ChrTenantAreaTable *chrTenantAreas;

/* a script of a tenant's behaviour */
typedef struct ChrTenantCommand {
    u16 op;
    u16 arg2;
    u16 arg3;
} ChrTenantCommand;

typedef struct ChrTenantTrack {
    u16 pad0;
    s16 unk2;           /* cleared on loading; never read */
    s16 unk4;           /* likewise */
    ChrTenantCommand commands[32];
} ChrTenantTrack;

/* one of the models of a tenant that is a chain of them */
typedef struct TenantPart {
    u16 motion;
    u8 drift;           /* 1: closing up, 2: dropping back */
    u8 type;            /* 0: none; for a monster, how many came */
    u8 curType;         /* and how many are left */
    s8 gap;             /* how many points of the trail behind the one before */
    u8 pad6[2];
    FieldActorModel *model;
    s16 moveCmd;        /* its fade or glow command; -1 without a model */
} TenantPart;

/* The rest of a tenant with TENANT_HAS_PARTS. */
typedef struct TenantRecord {
    s16 formation;      /* the battle's, when one starts */
    s16 range;          /* how far it sees */
    s16 fov;            /* and how wide, in degrees */
    u8 unk6;            /* from TenantDef; never read */
    s8 senses;          /* TENANT_SENSE_* and TENANT_CHAIN_* */
    s16 flagId;         /* the scenario flag that keeps it hidden */
    s16 soundWait;      /* frames between its sounds, */
    s16 soundWaitRange; /* plus up to this many */
    u16 sound;
    u16 alertSound;     /* played when it notices the leader; from the first TenantDefPart */
    s16 soundTimer;
    TenantPart parts[4];
    s32 trail;          /* the parts follow it along this, when there are two or more */
} TenantRecord;

#define TENANT_SENSE_HEARING 1
#define TENANT_SENSE_SIGHT 4
#define TENANT_CHAIN_HOLD 8      /* the followers keep their gaps */
#define TENANT_CHAIN_SPRING 0x10 /* and close or widen them as the leader moves */

/* TenantChr.flags */
#define TENANT_SHOWN 0x1
#define TENANT_ACTIVE 0x2
#define TENANT_GROUND 0x4           /* stands on the ground */
#define TENANT_HAS_PARTS 0x10
#define TENANT_UPDATE 0x20
#define TENANT_POSED 0x40           /* keeps its own motion rather than walking */
#define TENANT_FACE_MOVE 0x80       /* turns the way it moves */
#define TENANT_SOLID 0x800
#define TENANT_PRESENT 0x1000       /* cleared by its scenario flag */
#define TENANT_FLY_MOVE 0x2000      /* moves over the ground, falling to its height */
#define TENANT_GROUND_ASIDE 0x8000  /* TENANT_GROUND, put aside for a fidget */

/* TenantChr.flags2 */
#define TENANT2_AI 0x1
#define TENANT2_STANCE 0x2          /* stays in motion 4 */
#define TENANT2_SOLID_ASIDE 0x4     /* TENANT_SOLID, put aside for a fidget */

/* TenantChr.aiState: which of the scripts of a set it runs */
#define TENANT_AI_FIRST 0
#define TENANT_AI_ROUTINE 1
#define TENANT_AI_NOTICED 2         /* it has seen the leader */
#define TENANT_AI_TURN_BACK 3

/* TenantChr.state while a command takes more than a frame */
#define TENANT_OP_APPEAR 0x11
#define TENANT_OP_DISAPPEAR 0x12
#define TENANT_OP_ICON 0x14
#define TENANT_OP_FIDGET 0x15
#define TENANT_OP_TURN 0x1C

/* a tenant as the map describes it */
typedef struct TenantDefPart {
    s16 id;             /* the model */
    u8 type;
    u8 pad3;
    u16 motion;
    s16 soundWait;
    s16 soundWaitRange;
    u16 sound;
    u16 unkC;
} TenantDefPart;

/* a tenant's place and scripts in the map's tables */
typedef struct TenantDefSlot {
    s16 place;
    s16 link[4];
} TenantDefSlot;

typedef struct TenantDef {
    u16 id;
    u16 kind;
    s16 model;
    u16 unk6;
    u16 flagId;
    s16 flags;
    f32 turn;           /* degrees */
    u16 formation;
    u16 fov;
    u16 range;
    u8 unk16;
    u8 pad17;
    TenantDefPart parts[4];
    TenantDefSlot slots[4]; /* its areas and scripts */
} TenantDef;

/* A townsperson or monster that lives on the map. */
typedef struct TenantChr {
    s16 kind;
    s16 no;
    u16 aiState;        /* TENANT_AI_* */
    u16 aiFlags;
    s16 flags;          /* TENANT_* */
    u16 flags2;         /* TENANT2_* */
    FieldActorModel *model;
    u8 pad10[0x4];
    f32 speed;
    f32 vel[3];
    s32 dir;            /* 0x10000 is a turn */
    f32 jump[3];        /* of a jump: the step along the ground and what is left of the rise */
    s32 turnStep;
    f32 from[3];
    s8 set;             /* which of the areas and sets of scripts */
    s8 state;           /* TENANT_OP_*: which command is under way */
    s8 pc;              /* the script's command; -1 while turning back */
    u8 pad47[0x1];
    s16 wait;           /* frames left of the command */
    s16 message;        /* what talking to it asks MsgRequest for; 0: nothing */
    TenantRecord *record;
    ChrTenantTrack *scripts[4][5];
    ChrTenantArea *areas[4];
    f32 radius;
    s32 area;
    s32 moves;          /* the move commands it is under */
} TenantChr;

typedef struct ChrTenantList {
    s32 count;
    TenantChr *chr;
} ChrTenantList;

extern ChrTenantList *chrTenants;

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
