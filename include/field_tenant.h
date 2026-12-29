/* The areas of the map that characters are tenants of. */
#ifndef FIELD_TENANT_H
#define FIELD_TENANT_H

#include "common.h"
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
} TenantRecord;

#define TENANT_SENSE_HEARING 1
#define TENANT_SENSE_SIGHT 4

/* The six places of a tenant's beat; a place at the origin is not used. */
typedef struct TenantPlaces {
    u8 unk0[0x20];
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
    u8 unk28[0xC];
    s32 turnStep;
    f32 from[3];
    s8 style;         /* which of the motion sets */
    s8 state;         /* which command is under way */
    s8 opDone;
    u8 unk47[0x1];
    s16 wait;         /* frames left of the command */
    u8 unk4A[0x2];
    TenantRecord *record;
    TenantMotionSet motionSets[4];
    TenantPlaces *places;
    u8 unkA4[0xC];
    f32 radius;
    s32 area;
    s32 moves;        /* the move commands it is under */
} TenantChr;

void ChrTenantAreaAlloc(s32 count);
ChrTenantArea *ChrTenantAreaGet(s32 index);
s32 ChrTenantAreaSetUsed(u32 count);

#endif
