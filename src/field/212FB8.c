#include "common.h"

/* a button's pressure, 0 to 1 */
f32 PadPressureRatio(u32 pressure) {
    return (f32) pressure / 255.0f;
}
