#include "common.h"

f32 thInvDepth(f32 x) {
    x = x != 0.0f ? -(1.0f / x) : 0.0f;
    return x + 65535.0f;
}
