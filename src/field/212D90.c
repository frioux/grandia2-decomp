#include "common.h"
#include "field_camera.h"

extern CamPad *gFieldPad;

void func_00212D90(void) {
    if (!(D_00239DB8.flags & 1)) {
        CamPadTurn(gFieldPad, &D_00239DB8);
    }
}
