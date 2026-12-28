/* PARKED at score 1965: constant registers and loop pointers differ. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Point;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;
typedef struct  {
    u8 pad0[8];
    Point position;
} Parent;
typedef struct  {
    u8 pad0[0xA];
    s16 shape;
    u8 padC[4];
    Parent *parent;
    Point position;
    u8 pad20[0x38 - 0x20];
    Point from;
    f32 length;
    f32 toY;
    f32 toZ;
} SoundSource;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    u32 colour;
} Vertex;
typedef struct  {
    f32 unk0;
    f32 scale;
    u8 pad8[8];
    f32 centreX;
    f32 centreY;
    u8 pad18[0x2C - 0x18];
    f32 aspect;
} Screen;
extern s32 D_00236B48;

typedef struct  {
    f32 unk0;
    Point target;
} Camera;
extern Camera D_00239DB8;
extern Screen D_00239E28;
extern Vertex D_00246560[];

s32 SndGetEmitterCount(void);
SoundSource *SndGetEmitter(s32 index);
void func_00232880(Vector *position, Vector *size, u32 colour);
void func_00232BD8(Vector *from, Vector *to, u32 colour);
void func_00214658(Vector *position);
void func_002146B0(s32 pitch, s32 yaw, s32 roll);
void func_002147A0(s32 angle, f32 *sine, f32 *cosine);
void func_002148A8(Vertex *out, Vertex *in);

void func_00185F28(void) {
    f32 dirZ;
    Vector position;
    Vector unused0;
    Vector ball;
    Vector from;
    Vector to;
    Vector size;
    Vector unused1;
    Vector end;
    Vector up;
    s32 count = SndGetEmitterCount();
    s32 i;
    s32 j;
    s32 angle;
    s32 yaw;
    s32 pitch;
    f32 sine;
    f32 cosine;
    if (D_00236B48 == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        SoundSource *source = SndGetEmitter(i);
        if (source->parent != ((void *) 0)) {
            position.x = source->parent->position.x;
            position.y = source->parent->position.y;
            position.z = source->parent->position.z;
        } else {
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = 0.0f;
        }
        switch (source->shape) {
            case 0:
                ball.x = 30.0f;
                ball.y = 30.0f;
                ball.z = 30.0f;
                position.x = source->position.x;
                position.y = source->position.y;
                position.z = source->position.z;
                func_00232880(&position, &ball, 0xFFC00000);
                break;
            case 1:
                from.x = (position.x + source->from.x) + source->position.x;
                from.y = (position.y + source->from.y) + source->position.y;
                from.z = (position.z + source->from.z) + source->position.z;
                to.x = (position.x + source->length) + source->position.x;
                to.y = (position.y + source->toY) + source->position.y;
                to.z = (position.z + source->toZ) + source->position.z;
                func_00232BD8(&from, &to, 0xFFC00000);
                break;
            case 2: {
                f32 aspect = D_00239E28.aspect;
                f32 scale = D_00239E28.scale;
                f32 centreX = D_00239E28.centreX;
                f32 centreY = D_00239E28.centreY;
                f32 length;
                f32 dirY;
                f32 dirX;
                size.x = 30.0f;
                size.y = 30.0f;
                size.z = 30.0f;
                up.x = 0.0f;
                up.y = 1.0f;
                up.z = 0.0f;
                up.w = 0.0f;
                position.x = source->position.x;
                position.y = source->position.y;
                position.z = source->position.z;
                func_00232880(&position, &size, 0xFFC00000);
                length = source->length;
                dirY = source->from.y;
                dirX = source->from.x;
                dirZ = source->from.z;
                end.x = position.x + (dirX * length);
                end.y = position.y + (dirY * length);
                end.z = position.z + (dirZ * length);
                func_00232BD8(&position, &end, 0xFF00C000);
                end.x = D_00239DB8.target.x;
                end.y = D_00239DB8.target.y;
                end.z = D_00239DB8.target.z;
                func_00232BD8(&position, &end, 0xFFC0C0C0);
                if (fabsf(dirY) > 0.999999f) {
                    pitch = 0x4000;
                    yaw = 0;
                } else {
                    if (dirZ < 0.0f) {
                        yaw = (s32) (((*((f32 (**)(f32)) 0x101908))(-dirX) * 65536.0) / 6.283184);
                    } else
                        if (dirX < 0.0f) {
                        yaw = 0x8000 - ((s32) (((*((f32 (**)(f32)) 0x101908))(-dirX) * 65536.0) / 6.283184));
                    } else {
                        yaw = (-0x8000) - ((s32) (((*((f32 (**)(f32)) 0x101908))(-dirX) * 65536.0) / 6.283184));
                    }
                    pitch = (s32) (((*((f32 (**)(f32)) 0x101908))(dirY) * 65536.0) / 6.283184);
                }
                (*((void (**)()) 0x10087C))(i);
                angle = 0;
                func_00214658(&position);
                func_002146B0(pitch, yaw, 0);
                for (i = 0; i < 17; i++) {
                    func_002147A0(angle, &sine, &cosine);
                    angle += 0x1000;
                    D_00246560[i].x = sine * length;
                    D_00246560[i].y = cosine * length;
                    D_00246560[i].z = 0.0f;
                    *((f32 *) (&D_00246560[i].colour)) = 1.0f;
                }
                for (i = 0; i < 17; i++) {
                    func_002148A8(&D_00246560[i], &D_00246560[i]);
                }
                for (i = 0; i < 17; i++) {
                    f32 x = D_00246560[i].x;
                    f32 w;
                    f32 f;
                    if (D_00246560[i].z <= 1.0) {
                        do {
                        }
                        while (0);
                        w = 1.0f;
                    } else {
                        w = 1.0f / D_00246560[i].z;
                    }
                    f = scale * w;
                    D_00246560[i].colour = 0xFF0000C0;
                    D_00246560[i].x = (x * f) + centreX;
                    D_00246560[i].y = f;
                    D_00246560[i].y = (D_00246560[i].y * (D_00246560[i].y * aspect)) + centreY;
                    do {
                        D_00246560[i].z = w;
                    }
                    while (0);
                }
                (*((void (**)()) 0x1005E4))(D_00246560, i, 0, pitch);
                (*((void (**)(void)) 0x10080C))();
                break;
            }
        }
    }
}
