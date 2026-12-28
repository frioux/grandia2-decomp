/* Parked: score 630. The rising numbers over units; float registers of the sums and a few loads differ. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    f32 x;
    f32 y;
} Point;
typedef struct  {
    s32 kind;
    s32 time;
    s32 value;
    Vec world;
    f32 rise;
    f32 scale;
    Point screen;
    Point push;
} Popup;
extern Popup btlHudDamageNums[];
extern s32 D_00165648;
extern void UtilWorldToScreen();

inline static f32 Abs(f32 value) {
    return __builtin_fabsf(value);
}

void func_00137500(void) {
    Popup *popup = btlHudDamageNums;
    s32 i;
    s32 j;
    for (i = 0; i < 32; i++, popup++) {
        if (popup->kind == 0) {
            continue;
        }
        if (popup->time < 0) {
            if (D_00165648 != 0xC) {
                continue;
            }
            popup->time = 0;
        }
        if (popup->kind & 0x1000) {
            if ((popup->time < 0x18) && (popup->time & 1)) {
                if (popup->time & 2) {
                    popup->rise += ((24.0f - (popup->time & 0xFC)) / 24.0f) * 16.0f;
                } else {
                    popup->rise -= ((24.0f - (popup->time & 0xFC)) / 24.0f) * 16.0f;
                }
            }
            if (popup->time >= 0x21) {
                popup->scale = ((popup->time - 0x20) * 0.015625f) + 2.0f;
            }
        } else
            if (popup->kind & 0x2000) {
            if (popup->time < 0x20) {
                f32 sine = (*((f32 (**)(s32)) 0x100A44))(popup->time << 9);
                f32 rest = 1.0f - sine;
                popup->rise = (sine * (-48.0f)) - 48.0f;
                popup->scale = (*((f32 (**)(s32)) 0x100598))((s32) (((1.0f - (rest * rest)) * 163840.0f) + 32768.0f));
            } else {
                popup->scale = 1.0f - ((popup->time - 32.0f) * 0.0078125f);
            }
        } else {
            if (popup->time < 0x1C) {
                popup->rise += (popup->time * 0.5f) + (-10.0f);
            }
            popup->scale = (popup->time * 0.015625f) + 1.0f;
        }
        if ((++popup->time) >= 0x41) {
            popup->kind = 0;
        }
        if (popup->scale != 0.0f) {
            f32 size;
            f32 width;
            f32 count;
            f32 sumX;
            f32 sumY;
            sumY = 0.0f;
            do {
                UtilWorldToScreen(0, &popup->world, &popup->screen, 0);
            }
            while (0);
            sumX = sumY;
            count = sumY;
            size = Abs(popup->value);
            popup->screen.y += 64.0f;
            if (size >= 1000.0f) {
                width = (popup->scale * 12.0f) * 4.0f;
            } else
                if (size >= 100.0f) {
                width = (popup->scale * 12.0f) * 3.0f;
            } else
                if (size >= 10.0f) {
                width = 2.0f * (popup->scale * 12.0f);
            } else {
                width = popup->scale * 12.0f;
            }
            for (j = 0; j < 32; j++) {
                if (((j != i) && (btlHudDamageNums[j].kind != 0)) && (btlHudDamageNums[j].time >= 0)) {
                    f32 x = btlHudDamageNums[j].screen.x + btlHudDamageNums[j].push.x;
                    f32 y = (btlHudDamageNums[j].screen.y + btlHudDamageNums[j].push.y) + btlHudDamageNums[j].rise;
                    f32 dy = (((popup->screen.y + popup->push.y) + popup->rise) - y) * ((popup->scale * 24.0f) / width);
                    f32 dx = (popup->screen.x + popup->push.x) - x;
                    if ((*((f32 (**)(f32)) 0x100A4C))((dx * dx) + (dy * dy)) < width) {
                        sumX += x;
                        sumY += y;
                        count += 1.0f;
                    }
                }
            }
            if (count > 0.0f) {
                f32 dy = (((popup->screen.y + popup->push.y) + popup->rise) - (sumY / count)) * ((popup->scale * 24.0f) / width);
                f32 dx = (popup->screen.x + popup->push.x) - (sumX / count);
                f32 length = (*((f32 (**)(f32)) 0x100A4C))((dx * dx) + (dy * dy));
                if (length > 1.0f) {
                    popup->push.x += 2.0f * (dx / length);
                    popup->push.y += 2.0f * (dy / length);
                } else {
                    popup->push.y -= 2.0f;
                }
            }
        }
    }
}
