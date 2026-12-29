#include "common.h"

/* the list FldMoveCmdGlobalUpdate runs each frame */
typedef struct Character {
    s16 id;
    s8 group;
    s8 member;
    s8 state;
    u8 pad5[0x1F];
    struct Character *next;
} Character;

typedef struct {
    s16 kind;
    u8 pad2[0x2A];
    Character *first;
    u8 pad30[0x88];
    Character *other;
} Owner;

extern Character *fldMoveCmdGlobalList;
extern void FldMoveCmdFree(Character *);

s32 FldMoveCmdGlobalCancelKind(s32 group, s32 member) {
    Character *character;
    for (character = fldMoveCmdGlobalList; character != ((void *) 0); character = character->next) {
        if ((character->group == group) && (character->member == member)) {
            character->state = 2;
        }
    }
    return 1;
}

/* takes the node with `id` out of the owner's list and frees it */
s32 FldObjMoveCmdRemoveById(Owner *owner, s16 id) {
    Character **head = owner->kind == 0x14 ? &owner->first : &owner->other;
    Character *last = *head;
    Character *node;

    if (last == NULL) {
        return 0;
    }
    if (last->id == id) {
        *head = last->next;
        last = last->next;
    }
    /* `last` never advances: an id further down the list is never reached */
    while (last->next != NULL) {
        if (last->next->id == id) {
            node = last->next;
            last->next = node->next;
            FldMoveCmdFree(node);
            return 1;
        }
    }
    return 0;
}

/* adds to the end of the list */
void FldMoveCmdGlobalAppend(Character *node) {
    Character *last = fldMoveCmdGlobalList;

    if (last == NULL) {
        fldMoveCmdGlobalList = node;
        return;
    }
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = node;
    node->next = NULL;
}
