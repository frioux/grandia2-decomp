/*
 * A party member as the field walks it about. The field names are the labels
 * of the debug menu's party page.
 */
#ifndef FIELD_PARTY_H
#define FIELD_PARTY_H

#include "common.h"

/* the part of a party member's model that says where it is and how it moves */
typedef struct FieldActorModel {
    u8 pad0[4];
    s32 flags;   /* 8: not there */
    f32 pos[3];
    s32 ang[3];  /* 0x10000 is a turn */
    f32 scl[3];
    u16 partCount;
    u8 pad2E[4];
    u16 attr;    /* +0x32 */
    u16 blend;
    u8 alpha;
    u8 pressed;  /* counts up while an area of kind 4 is over it */
    s16 motion;  /* +0x38 */
    u8 pad3A[6];
    f32 frame;   /* +0x40 */
    f32 motSpeed;
    u8 pad48[0x10];
    f32 yaw;
    u8 pad5C[4];
    f32 radius;
    s32 texList; /* +0x64 */
} FieldActorModel;

/* bits of FieldActorModel.attr that the motion code tests */
#define MODEL_ATTR_PAUSED 0x100         /* the motion does not advance */
#define MODEL_ATTR_HOLD_END 0x200

typedef struct FieldActor {
    u8 pad0[2];
    s16 chrNo;
    s8 status;
    s8 status2;
    s16 mode;
    s16 attr; /* 4: collides */
    s8 df;
    u8 padB[5];
    f32 speed;
    f32 vector[3];
    s32 direction; /* 0x10000 is a turn */
    FieldActorModel *model;
    s32 onTarget;
    s32 moves;    /* the move commands it is under */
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

FieldActor *PartyMemberGet(s32 index);

#endif
