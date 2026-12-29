/*
 * A party member as the field walks it about. The field names are the labels
 * of the debug menu's party page.
 */
#ifndef FIELD_PARTY_H
#define FIELD_PARTY_H

#include "common.h"
#include "field_trail.h"

struct FldMoveCmd;

/* the part of a party member's model that says where it is and how it moves */
typedef struct FieldActorModel {
    u8 pad0[2];
    u16 kind;
    u32 flags;   /* 8: not there */
    f32 pos[3];
    s32 ang[3];  /* 0x10000 is a turn */
    u8 pad20[0x12];
    u16 attr;    /* +0x32 */
    u16 blend;
    u8 alpha;
    u8 pressed;  /* counts up while an area of kind 4 is over it */
    s16 motion;  /* +0x38 */
    u8 pad3A[2];
    void *work;  /* +0x3C */
    f32 frame;   /* +0x40 */
    f32 motSpeed;
    f32 moved[3]; /* how far it was last moved */
    f32 unk54;
    f32 yaw;
    s32 unk5C;
    f32 radius;
    s32 texList; /* +0x64 */
} FieldActorModel;

typedef struct FieldActor {
    s16 unk0;
    s16 chrNo;
    s8 status;
    s8 status2;
    s16 mode;
    s16 attr; /* 4: collides */
    s8 df;
    u8 padB;
    s16 timer;
    s16 unkE;
    f32 speed;
    f32 vector[3];
    s32 direction; /* 0x10000 is a turn */
    FieldActorModel *model;
    void *onTarget; /* the floor under it */
    struct FldMoveCmd *moves; /* the move commands it is under */
} FieldActor;

/* A tenant (model at 0xC) or a party member (partyModel at 0x24), for the
 * occasion handlers that treat both alike. */
typedef struct OccWho {
    u8 unk0[0x8];
    u16 flags;
    u16 actFlags;
    FieldActorModel *model;
    u8 unk10[0x14];
    FieldActorModel *partyModel;
} OccWho;

/* gParty: who walks the map together, and the leader's trail */
typedef struct {
    s8 unk0;
    u8 flags;
    s16 count;              /* +0x2 */
    FieldActor *members[16];
    ChrTrail *trail;        /* +0x44 */
} PartyState;

FieldActor *PartyMemberGet(s32 index);

#endif
