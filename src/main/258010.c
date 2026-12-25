#include "common.h"

extern char D_003FC310[];
extern void func_002A6A80(char *);
extern char D_003FC320[];

void njDistanceL2L(void) {
    func_002A6A80(D_003FC310);
}

void njDistanceL2PL(void) {
    func_002A6A80(D_003FC320);
}

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    Vec p, d;
} Line;
extern f32 sqrtf(f32);

f32 func_00258030(Vec *p, Line *l, Vec *out) {
    f32 t;
    f32 dx, dy, dz;

    if (out != 0) {
        t = -(l->d.x * (l->p.x - p->x) + l->d.y * (l->p.y - p->y) + l->d.z * (l->p.z - p->z)) / (l->d.x * l->d.x + l->d.y * l->d.y + l->d.z * l->d.z);
        out->x = l->p.x + t * l->d.x;
        out->y = l->p.y + t * l->d.y;
        out->z = l->p.z + t * l->d.z;
        dx = out->x - p->x;
        dy = out->y - p->y;
        dz = out->z - p->z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
}
