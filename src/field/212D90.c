#include "common.h"

extern u16 camField;
extern s32 gFieldPad;
extern void func_00213020(s32, u16 *);

void func_00212D90(void) {
    if (!(camField & 1)) {
        func_00213020(gFieldPad, &camField);
    }
}
