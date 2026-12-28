#include "common.h"

s32 ChrTenantAreaContains(f32 *p, f32 *box) {
    f32 x0 = box[0];
    f32 z0 = box[1];
    f32 x1 = box[2];
    f32 z1 = box[3];
    f32 t;
    f32 x, z;

    if (x1 < x0) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (z1 < z0) {
        t = z0;
        z0 = z1;
        z1 = t;
    }
    x = p[0];
    z = p[2];
    if (x < x0) {
        return 0;
    }
    if (x1 < x) {
        return 0;
    }
    if (z < z0) {
        return 0;
    }
    if (z1 < z) {
        return 0;
    }
    return 1;
}
