#include "common.h"

extern void BtlChrStateNone(void);
extern void ActionApproach(void);
extern void BtlChrStateCommand(void);
extern void ActionPartyVictoryFollow(void);
extern void ActionPartyVictory(void);
extern void ActionPartyEscape(void);
extern void ActionPartyEscapeFollow(void);
extern void BtlChrStateHitRecover(void);
extern void BtlChrStateHitBlocked(void);
extern void BtlChrStateHitLight(void);
extern void BtlChrStateHitHeavy(void);
extern void BtlChrStateKo(void);
extern void BtlChrStateEvade(void);
extern void BtlChrStateHitGuard(void);
extern void BtlChrStateDefend(void);
extern void ActionPartyUseItem(void);
extern void ActionPartyCombo(void);
extern void ActionPartyCritical(void);
extern void BtlChrStateItem(void);
extern void BtlChrStateMagic(void);
extern void BtlChrStateSpecialCast(void);

typedef struct {
    u8 pad[0xE8];
    void (*routine)(void);
    void (*previous)(void);
} ScriptedObject;

/* Chooses the routine an object runs from a command number. */
void BtlChrStateSetHandler(ScriptedObject *object, s32 command) {
    switch (command) {
    case 0x2:
        object->routine = BtlChrStateKo;
        return;
    case 0x40:
        object->routine = BtlChrStateHitRecover;
        return;
    case 0x41:
        object->routine = BtlChrStateHitLight;
        return;
    case 0x42:
        object->routine = BtlChrStateHitHeavy;
        return;
    case 0x43:
        object->routine = BtlChrStateHitGuard;
        return;
    case 0x44:
        object->routine = BtlChrStateEvade;
        return;
    case 0x45:
        object->routine = BtlChrStateHitBlocked;
        return;
    case 0x7F:
        object->routine = object->previous;
        return;
    case 0x80:
        object->routine = ActionApproach;
        return;
    case 0x81:
        object->routine = BtlChrStateCommand;
        return;
    case 0x82:
        object->routine = ActionPartyVictoryFollow;
        return;
    case 0x83:
        object->routine = ActionPartyVictory;
        return;
    case 0x84:
        object->routine = BtlChrStateDefend;
        return;
    case 0x85:
        object->routine = ActionPartyCombo;
        return;
    case 0x86:
        object->routine = ActionPartyCritical;
        return;
    case 0x87:
        object->routine = ActionPartyUseItem;
        return;
    case 0x88:
        object->routine = ActionPartyEscape;
        return;
    case 0x89:
        object->routine = ActionPartyEscapeFollow;
        return;
    case 0xA0:
        object->routine = BtlChrStateMagic;
        return;
    case 0xA1:
        object->routine = BtlChrStateSpecialCast;
        return;
    case 0xA3:
        object->routine = BtlChrStateItem;
        return;
    default:
        object->routine = BtlChrStateNone;
        return;
    }
}
