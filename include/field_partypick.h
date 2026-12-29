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

#endif
