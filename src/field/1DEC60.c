#include "common.h"
#include "slots.h"

typedef struct Face {
    s32 kind;
    f32 v0[3];
    f32 e1[3];
    f32 e2[3];
    f32 normal[3];
    s32 pad34[2];
    s32 attr;
} Face;

#define SQRT(x) sqrtf(x)

/* Keeps a sphere of radius r moving by v from pos in front of a face. */
s32 MapPolyWallSlide(f32 *pos, f32 *v, Face *face, f32 r) {
    f32 *p;
    f32 dx, dy, dz, before;
    f32 hx, hy, hz, rx, ry, rz;
    f32 nx, ny, nz, k, d;
    f32 x, y, z;
    f32 t;
    s32 hit;
    s32 unused[4]; /* the frame has room for it */

    hit = 0;
    do { /* left by break, with nothing hit */
        p = pos;
        nx = face->normal[0];
        ny = face->normal[1];
        nz = face->normal[2];
        dx = *p++;
        dy = *p++;
        dz = *p;
        dx -= face->v0[0];
        dy -= face->v0[1];
        dz -= face->v0[2];
        d = dx * nx + dy * ny + dz * nz;
        before = d;
        if (before < 0.0f) {
            break;
        }
        p = v;
        x = *p++;
        y = *p++;
        k = *p;
        x += dx;
        y += dy;
        k += dz;
        d = x * nx + y * ny + k * nz;
        if (r < d) {
            break;
        }
        d = before;
        if (d < r) {
            k = r - d;
            hx = nx * k;
            hy = ny * k;
            hz = nz * k;
            p = v;
            rx = *p++;
            ry = *p++;
            rz = *p;
        } else {
            p = v;
            x = *p++;
            y = *p++;
            k = *p;
            t = x * nx + y * ny + k * nz;
            k = __builtin_fabsf(t);
            if (__builtin_fabsf(k) < 0.01f) {
                break;
            }
            p = v;
            hx = *p++;
            hy = *p++;
            hz = *p;
            k = (d - r) / k;
            p = v;
            rx = *p++;
            ry = *p++;
            rz = *p;
            hx *= k;
            hy *= k;
            hz *= k;
            k = 1.0f - k;
            rx *= k;
            ry *= k;
            rz *= k;
        }
        k = nx;
        nx = -nz;
        nz = k;
        d = rx * nx + rz * nz;
        if (d < 0.0f) {
            nx = -nx;
            nz = -k;
        }
        k = 1.0f / SQRT(nx * nx + nz * nz);
        d = (nx * rx + nz * rz) * k;
        k *= d;
        rx = nx * k;
        rz = nz * k;
        p = v;
        *p++ = hx + rx;
        *p++ = hy + ry;
        *p = hz + rz;
        hit = face->attr;
    } while (0);
    return hit;
}
