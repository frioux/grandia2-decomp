#include "common.h"

extern void FldMoveCmdFree(void *);
extern void FldMoveCmdUpdateGlobal1(void *);
extern void FldMoveCmdUpdateGlobal2(void *);
extern void FldMoveCmdUpdateGlobal3(void *);
extern void FldMoveCmdUpdateGlobal4(void *);
extern u8 gFieldMenuOpen;
extern void *fldMoveCmdGlobalList;

void FldMoveCmdGlobalUpdate(void) {
    s8 temp_v1;
    void *temp_v0;
    void *var_s0;
    void *var_s2;
    var_s0 = fldMoveCmdGlobalList;
    var_s2 = 0;
    if (var_s0 != 0) {
        do {
            temp_v1 = *((s8 *) (((u8 *) var_s0) + 2));
            switch (temp_v1) {
                case 1:
                    FldMoveCmdUpdateGlobal1(var_s0);
                    break;
                case 2:
                    if (gFieldMenuOpen == 0) {
                    FldMoveCmdUpdateGlobal2(var_s0);
                }
                    break;
                case 3:
                    if (gFieldMenuOpen == 0) {
                    FldMoveCmdUpdateGlobal3(var_s0);
                }
                    break;
                case 4:
                    if (gFieldMenuOpen == 0) {
                    FldMoveCmdUpdateGlobal4(var_s0);
                }
                    break;
            }
            if ((*((s8 *) (((u8 *) var_s0) + 4))) == 3) {
                temp_v0 = *((void **) (((u8 *) var_s0) + 0x24));
                if (var_s2 == 0) {
                    fldMoveCmdGlobalList = temp_v0;
                } else {
                    *((void **) (((u8 *) var_s2) + 0x24)) = temp_v0;
                }
                FldMoveCmdFree(var_s0);
            } else {
                var_s2 = var_s0;
            }
            var_s0 = *((void **) (((u8 *) var_s0) + 0x24));
        }
        while (var_s0 != 0);
    }
}

void FldMoveCmdGlobalFreeAll(void) {
    void *temp_v0;
    void *var_s0;
    temp_v0 = fldMoveCmdGlobalList;
    if (temp_v0 != 0) {
        var_s0 = *((void **) (((u8 *) temp_v0) + 0x24));
        FldMoveCmdFree(temp_v0);
        fldMoveCmdGlobalList = 0;
        if (var_s0 != 0) {
            do {
                FldMoveCmdFree(var_s0);
                var_s0 = *((void **) (((u8 *) var_s0) + 0x24));
            }
            while (var_s0 != 0);
        }
    }
}

typedef struct Node {
    u8 pad0[0x24];
    struct Node *next;
    u8 pad28[4];
    struct Node *child;
} Node;

typedef struct {
    s16 kind;
    u8 pad2[0x2A];
    Node *first;
    u8 pad30[0x88];
    Node *other;
} Owner;

void FldObjMoveCmdAppend(Owner *owner, Node *node) {
    Node **head = owner->kind == 0x14 ? &owner->first : &owner->other;
    Node *last;
    Node *next;

    if (*head == NULL) {
        *head = node;
        node->next = NULL;
        return;
    }
    last = *head;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = node;
    node->next = NULL;
}

void FldObjMoveCmdAppendDirect(Node *parent, Node *node) {
    Node *next;

    if (parent->child == NULL) {
        parent->child = node;
        return;
    }
    parent = parent->child;
    while (parent->next != NULL) {
        parent = parent->next;
    }
    parent->next = node;
    node->next = NULL;
}
