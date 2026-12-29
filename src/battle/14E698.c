#include "common.h"

extern void func_0014E820(void);
extern void ActionApproach(void);
extern void func_0014EE68(void);
extern void func_0014EFB0(void);
extern void func_0014F208(void);
extern void func_001504E0(void);
extern void func_00150998(void);
extern void func_00150AA8(void);
extern void func_00150C58(void);
extern void func_00150E28(void);
extern void func_00151130(void);
extern void func_00151608(void);
extern void func_00151EE8(void);
extern void func_00152B18(void);
extern void func_00152E28(void);
extern void func_00153228(void);
extern void func_00153898(void);
extern void func_001543B8(void);
extern void func_00154CE8(void);
extern void func_00155660(void);
extern void func_00156218(void);

typedef struct {
    u8 pad[0xE8];
    void (*routine)(void);
    void (*previous)(void);
} ScriptedObject;

/* Chooses the routine an object runs from a command number. */
void func_0014E698(ScriptedObject *object, s32 command) {
    switch (command) {
    case 0x2:
        object->routine = func_00151608;
        return;
    case 0x40:
        object->routine = func_00150AA8;
        return;
    case 0x41:
        object->routine = func_00150E28;
        return;
    case 0x42:
        object->routine = func_00151130;
        return;
    case 0x43:
        object->routine = func_00152B18;
        return;
    case 0x44:
        object->routine = func_00151EE8;
        return;
    case 0x45:
        object->routine = func_00150C58;
        return;
    case 0x7F:
        object->routine = object->previous;
        return;
    case 0x80:
        object->routine = ActionApproach;
        return;
    case 0x81:
        object->routine = func_0014EE68;
        return;
    case 0x82:
        object->routine = func_0014EFB0;
        return;
    case 0x83:
        object->routine = func_0014F208;
        return;
    case 0x84:
        object->routine = func_00152E28;
        return;
    case 0x85:
        object->routine = func_00153898;
        return;
    case 0x86:
        object->routine = func_001543B8;
        return;
    case 0x87:
        object->routine = func_00153228;
        return;
    case 0x88:
        object->routine = func_001504E0;
        return;
    case 0x89:
        object->routine = func_00150998;
        return;
    case 0xA0:
        object->routine = func_00155660;
        return;
    case 0xA1:
        object->routine = func_00156218;
        return;
    case 0xA3:
        object->routine = func_00154CE8;
        return;
    default:
        object->routine = func_0014E820;
        return;
    }
}
