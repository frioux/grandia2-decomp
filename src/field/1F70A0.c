#include "common.h"
#include "field_movecmd.h"
#include "slots.h"

typedef struct Light {
    u8 pad0[0x44];
    f32 pos[3];
    u8 pad50[0x10];
    f32 color[3];
} Light;

f32 InvSqrt(f32);
Light *func_00212DB8(void);

/* One frame of moving the light towards a place, or of pulsing its colour. */
void FldMoveCmdUpdateGlobal3(FldMoveCmd *cmd) {
    Light *l;
    f32 x, y, z;

    switch (cmd->type) {
    case 1: {
        FldMoveCmdMove *m;
        f32 len2, inv, speed;

        l = func_00212DB8();
        m = &cmd->u.move;
        if (cmd->state == 0) {
            cmd->state++;
        }
        x = cmd->u.move.pos[0] - l->pos[0];
        y = cmd->u.move.pos[1] - l->pos[1];
        z = cmd->u.move.pos[2] - l->pos[2];
        len2 = x * x + y * y + z * z;
        speed = m->speed;
        inv = InvSqrt(len2);
        if (speed < sqrtf(len2)) {
            f32 k = inv * speed;

            l->pos[0] += x * k;
            l->pos[1] += y * k;
            l->pos[2] += z * k;
        } else {
            l->pos[0] = cmd->u.move.pos[0];
            l->pos[1] = cmd->u.move.pos[1];
            l->pos[2] = cmd->u.move.pos[2];
            cmd->state = 3;
        }
        break;
    }
    case 2: {
        FldMoveCmdMove *m = &cmd->u.move;
        f32 a;

        l = func_00212DB8();
        if (cmd->state == 0) {
            cmd->state++;
        }
        a = (f32)(6.283 / m->speed) * cmd->frame;
        x = cmd->u.move.pos[0];
        y = cmd->u.move.pos[1];
        z = cmd->u.move.pos[2];
        l->color[0] = sinf(a) * x;
        l->color[1] = sinf(a) * y;
        l->color[2] = sinf(a) * z;
        if (cmd->state == 2) {
            l->color[0] = 0.0f;
            l->color[1] = 0.0f;
            l->color[2] = 0.0f;
            cmd->state = 3;
        } else {
            cmd->frame++;
            if (m->speed2 != 0.0f && m->speed2 < cmd->frame) {
                cmd->state = 2;
            }
        }
        break;
    }
    }
}
