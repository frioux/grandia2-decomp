/* score 1260 - 5 instructions more than the disc, so the shape of the code differs */
/* score about 1255 - an extra saved float register for the wrapped difference */
#include "common.h"

typedef struct  {
    f32 from;
    f32 to;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    f32 distance;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Tween;
typedef struct  {
    s32 unk0;
    s32 from;
    s32 to;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 turn;
} TweenSource;
typedef struct  {
    u8 pad0[0x1C];
    s32 angle2;
    u8 pad20[0x34];
    s32 angle0;
    s32 angle1;
} Turned;
extern f32 CamScrArgFloat(s32);
extern f32 CamWrapAngle180(f32);
extern s32 D_00248FEC;
extern s32 D_00248FF0;
extern s32 D_00248FB4;
extern s32 D_0024905C;
extern s32 D_00249060;
extern s32 D_00249024;

void CamScrTurnInterpStart(Tween *tween, s32 axis, TweenSource *source, Turned *current) {
    f32 from;
    f32 to;
    if (source->from == 0x7FFFFFFF) {
        switch (axis) {
            case 0:
                tween->from = (current->angle0 * 360.0) / 65536.0;
                break;
            case 1:
                do {
                tween->from = CamWrapAngle180((current->angle1 * 360.0) / 65536.0);
            }
            while (0);
                break;
            case 2:
                tween->from = (current->angle2 * 360.0) / 65536.0;
                break;
        }
    } else {
        tween->from = CamScrArgFloat(source->from);
        if (axis == 1) {
            tween->from = CamWrapAngle180(tween->from);
        }
    }
    if (source->to == 0x7FFFFFFB) {
        switch (axis) {
            case 0:
                tween->to = (D_00248FEC * 360.0) / 65536.0;
                break;
            case 1:
                tween->to = (D_00248FF0 * 360.0) / 65536.0;
                break;
            case 2:
                tween->to = (D_00248FB4 * 360.0) / 65536.0;
                break;
        }
    } else
        if (source->to == 0x7FFFFFFA) {
        switch (axis) {
            case 0:
                tween->to = (D_0024905C * 360.0) / 65536.0;
                break;
            case 1:
                tween->to = (D_00249060 * 360.0) / 65536.0;
                break;
            case 2:
                tween->to = (D_00249024 * 360.0) / 65536.0;
                break;
        }
    } else {
        tween->to = CamScrArgFloat(source->to);
        if (axis == 1) {
            tween->to = CamWrapAngle180(tween->to);
        }
    }
    tween->unk8 = source->unkC;
    tween->unkC = source->unk10;
    tween->unk10 = source->unk14;
    switch (source->turn) {
        case 0:
            from = tween->from;
            to = tween->to;
            if (from <= to) {
            if ((to - from) > 180.0) {
                to = to - 360.0;
                tween->to = to;
            }
        } else
            if ((from - to) >= 180.0) {
            to = tween->to + 360.0;
            tween->to = to;
        }
            break;
        case 1:
            from = tween->from;
            to = tween->to;
            if (to < from) {
            to = to + 360.0;
            tween->to = to;
        }
            break;
        case 2:
            from = tween->from;
            to = tween->to;
            if (from < to) {
            to = to - 360.0;
            tween->to = to;
        }
            do {
        }
        while (0);
            break;
        default:
            from = tween->from;
            to = tween->to;
            break;
    }
    tween->unk24 = 0;
    do {
    }
    while (0);
    tween->distance = to - from;
    tween->unk18 = 1;
    do {
    }
    while (0);
    tween->unk1C = 0;
    tween->unk20 = 1;
}
