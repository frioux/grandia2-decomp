#include "common.h"
#include "field_camera.h"

extern CamPad *gFieldPad;

void func_00212D90(void) {
    if (!(camField.flags & 1)) {
        CamPadTurn(gFieldPad, &camField);
    }
}
