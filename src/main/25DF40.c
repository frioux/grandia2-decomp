#include "common.h"

typedef struct {
    f32 x, y, z;
} V3;
extern V3 njCnkGaMultiLightPoint[];

void njCnkSetGaMultiLightPoint(s32 index, f32 x, f32 y, f32 z) {
    njCnkGaMultiLightPoint[index - 2].x = x;
    njCnkGaMultiLightPoint[index - 2].y = y;
    njCnkGaMultiLightPoint[index - 2].z = z;
}
