/* Parked: score 170. At the end of the loop over the chunks the disc loads the next header into one register and
   copies it to the other (as in EnvStageZoneInit). */
#include "common.h"
#include "slots.h"

/* Shakes every vertex of a model about where it rests. */
void ModelVlistJitter(s32 *part, s32 *rest, f32 width, f32 height, f32 depth) {
    s32 header;
    f32 *to;
    f32 *from;
    f32 offset;
    s32 count;
    s32 a;
    s32 b;
    f32 r;
    f32 t;

    for (header = *part; (u16)header != 0xFF; header = *part) {
        switch (header & 0xFFFF) {
        case 0x29:
        case 0x2A:
            count = ((s16 *)part)[3];
            to = (f32 *)(part + 2);
            from = (f32 *)(rest + 2);
            while (count > 0) {
                offset = (*to - *from) / (width + width);
                offset = (f32)((s32 (*)(void)) *(s32 *)syRandSlot)() * (1.0f / 32768.0f) * (0.5f - offset) +
                    (f32)((s32 (*)(void)) *(s32 *)syRandSlot)() * (1.0f / 32768.0f) * (-0.5f - offset);
                *to++ = *from++ + offset * 0.5f * width;
                offset = (*to - *from) / (height + height);
                a = ((s32 (*)(void)) *(s32 *)syRandSlot)();
                b = ((s32 (*)(void)) *(s32 *)syRandSlot)();
                t = (f32)b * (1.0f / 32768.0f);
                r = (f32)a * (1.0f / 32768.0f);
                offset = r * (0.5f - offset) + t * (-0.5f - offset);
                *to++ = *from++ + offset * 0.5f * height;
                offset = (*to - *from) / (depth + depth);
                offset = (f32)((s32 (*)(void)) *(s32 *)syRandSlot)() * (1.0f / 32768.0f) * (0.5f - offset) +
                    (f32)((s32 (*)(void)) *(s32 *)syRandSlot)() * (1.0f / 32768.0f) * (-0.5f - offset);
                *to++ = *from++ + offset * 0.5f * depth;
                header = *part;
                switch (header & 0xFFFF) {
                case 0x29:
                    to += 3;
                    from += 3;
                    break;
                case 0x2A:
                    to += 4;
                    from += 4;
                    break;
                }
                count--;
            }
            break;
        }
        rest += (*part >> 16) + 1;
        part += (*part >> 16) + 1;
    }
}
