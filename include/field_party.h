/*
 * A party member as the field walks it about. The field names are the labels
 * of the debug menu's party page.
 */
#ifndef FIELD_PARTY_H
#define FIELD_PARTY_H

#include "common.h"
#include "field_model.h"
#include "ninja.h"

#define PARTY_MAX 4

/* its model; the name is of before the type was shared */
typedef ChrModel FieldActorModel;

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
    NJS_OBJECT *shadow;
} FieldActor; /* size 0x34 */

#define ACTOR_SCRIPTED 0x40 /* in attr: an occasion moves it, it does not follow the leader */

/* two that are never in the line of members (PartyGetMemberById) */
#define PARTY_ID_LAMP 8 /* a point light goes with it; drawn at a part of the leader */
#define PARTY_ID_BIRD 9 /* flies along, or sits on the leader */

/* where the leader has been, the newest at `head` */
typedef struct {
    s32 head;
    u32 count;
    struct {
        f32 pos[3];
        s32 flags;
        f32 length; /* from the one before */
    } entries[1];
} PartyTrail;

/* the party: those in it, the leader first */
typedef struct {
    s8 stopped;   /* 1: the pad does not move it */
    u8 flags;
    s16 count;
    FieldActor *members[PARTY_MAX];
    FieldActor *ghosts[6]; /* copies of the leader, or of the next one when there is one */
    s32 unk2C[6];
    PartyTrail *trail;
} Party;

extern Party gParty;

FieldActor *PartyMemberGet(s32 index);
FieldActor *PartyGetMemberById(s32 id);

#endif
