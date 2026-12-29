#include "common.h"

extern void FieldCallProgram(s32);

void OccMovieForward(u8 *object) {
    FieldCallProgram(*(s16 *) (object + 0x20));
}
