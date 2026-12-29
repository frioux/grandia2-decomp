#include "common.h"

void MovieSplitTime(s32 rate, s32 samples, s32 *hours, s32 *minutes, s32 *seconds, s32 *centis) {
    s32 time;

    time = (f32)samples / (f32)rate * 100.0;
    *hours = time / 360000;
    *minutes = time / 6000 - *hours * 60;
    *seconds = time / 100 - *hours * 3600 - *minutes * 60;
    *centis = time % 100;
}
