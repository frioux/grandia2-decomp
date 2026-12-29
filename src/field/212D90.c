#include "common.h"
#include "field_camera.h"

extern CamPad *gFieldPad;

void CamPadTurnUpdate(void) {
    if (!(camField.flags & 1)) {
        CamPadTurn(gFieldPad, &camField);
    }
}
