#include "ninja.h"

typedef struct {
    f32 m[16];
} Matrix;

extern void func_0025A3E0(f32 *, Matrix *);

/* turn a matrix by the three angles of a motion key */
void func_00268BE0(f32 *m, s32 ax, s32 ay, s32 az) {
    Matrix rot[2]; /* the second is never used; it gives the frame its size */
    f32 sx = func_0025D528(ax);
    f32 cx = func_00257DD0(ax);
    f32 sy = func_0025D528(ay);
    f32 cy = func_00257DD0(ay);
    f32 sz = func_0025D528(az);
    f32 cz = func_00257DD0(az);

    rot[0].m[15] = 1.0f;
    rot[0].m[3] = 0.0f;
    rot[0].m[7] = 0.0f;
    rot[0].m[11] = 0.0f;
    rot[0].m[12] = 0.0f;
    rot[0].m[13] = 0.0f;
    rot[0].m[14] = 0.0f;
    rot[0].m[10] = cx * cy;
    rot[0].m[1] = cy * sz;
    rot[0].m[2] = -sy;
    rot[0].m[6] = sx * cy;
    rot[0].m[0] = cy * cz;
    rot[0].m[4] = -(cx * sz) + sx * sy * cz;
    rot[0].m[5] = cx * cz + sx * sy * sz;
    rot[0].m[8] = sx * sz + cx * sy * cz;
    rot[0].m[9] = -(sx * cz) + cx * sy * sz;
    func_0025A3E0(m, &rot[0]);
}
