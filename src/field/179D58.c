#include "common.h"
#include "field_party.h"
#include "field_pad.h"

/* debug: with Y and X held, up and down move the leader in height */
void DebugMoveLeaderHeight(void) {
    FieldActor *leader;

    if ((gFieldPad->down & PAD_Y) && (gFieldPad->held & PAD_X)) {
        leader = PartyMemberGet(0);
        if (gFieldPad->held & PAD_UP) {
            leader->model->pos[1] += 10.0f;
        }
        if (gFieldPad->held & PAD_DOWN) {
            leader->model->pos[1] -= 10.0f;
        }
    }
}
