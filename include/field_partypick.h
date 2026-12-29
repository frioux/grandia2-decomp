/* The screen that asks the player to pick a party member. */
#ifndef FIELD_PARTYPICK_H
#define FIELD_PARTYPICK_H

#include "common.h"
#include "field_party.h"

#define PARTY_PICK_MAX 4

typedef struct {
    s32 mode; /* 0: the members are tenants of the map; else the party */
    s32 member[PARTY_PICK_MAX]; /* 0xFF: none */
    FieldActorModel *model[PARTY_PICK_MAX];
} PartyPickScreen;

/* the map's camera configuration, as far as the screen uses it */
typedef struct {
    u8 pad0[0x40];
    struct {
        u8 chr; /* tenant of the member */
        u8 obj; /* object that goes with them */
    } member[PARTY_PICK_MAX];
} PartyPickConfig;

#endif
