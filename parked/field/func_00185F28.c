/* PARKED at score 1965: constant registers and loop pointers differ. */
#include "common.h"
#include "slots.h"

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
extern s32 gDebugMotionShow;

typedef struct  {
    f32 unk0;
    Point target;
} Camera;
extern Camera camField;
extern Screen gFieldDisplay;
extern Vertex D_00246560[];

s32 SndGetEmitterCount(void);
SoundSource *SndGetEmitter(s32 index);
void DbgDrawBox(Vector *position, Vector *size, u32 colour);
void DbgDrawLine(Vector *from, Vector *to, u32 colour);
void MtxTranslateVec(Vector *position);
void MtxRotate(s32 pitch, s32 yaw, s32 roll);
void MtxSinCos(s32 angle, f32 *sine, f32 *cosine);
void MtxTransformFull(Vertex *out, Vertex *in);

void DebugSoundEmittersDraw(void) {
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
    if (gDebugMotionShow == 0) {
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
                DbgDrawBox(&position, &ball, 0xFFC00000);
                break;
            case 1:
                from.x = (position.x + source->from.x) + source->position.x;
                from.y = (position.y + source->from.y) + source->position.y;
                from.z = (position.z + source->from.z) + source->position.z;
                to.x = (position.x + source->length) + source->position.x;
                to.y = (position.y + source->toY) + source->position.y;
                to.z = (position.z + source->toZ) + source->position.z;
                DbgDrawLine(&from, &to, 0xFFC00000);
                break;
            case 2: {
                f32 aspect = gFieldDisplay.aspect;
                f32 scale = gFieldDisplay.scale;
                f32 centreX = gFieldDisplay.centreX;
                f32 centreY = gFieldDisplay.centreY;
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
                DbgDrawBox(&position, &size, 0xFFC00000);
                length = source->length;
                dirY = source->from.y;
                dirX = source->from.x;
                dirZ = source->from.z;
                end.x = position.x + (dirX * length);
                end.y = position.y + (dirY * length);
                end.z = position.z + (dirZ * length);
                DbgDrawLine(&position, &end, 0xFF00C000);
                end.x = camField.target.x;
                end.y = camField.target.y;
                end.z = camField.target.z;
                DbgDrawLine(&position, &end, 0xFFC0C0C0);
                if (fabsf(dirY) > 0.999999f) {
                    pitch = 0x4000;
                    yaw = 0;
                } else {
                    if (dirZ < 0.0f) {
                        yaw = (s32) ((asinf(-dirX) * 65536.0) / 6.283184);
                    } else
                        if (dirX < 0.0f) {
                        yaw = 0x8000 - ((s32) ((asinf(-dirX) * 65536.0) / 6.283184));
                    } else {
                        yaw = (-0x8000) - ((s32) ((asinf(-dirX) * 65536.0) / 6.283184));
                    }
                    pitch = (s32) ((asinf(dirY) * 65536.0) / 6.283184);
                }
                (*((void (**)()) njPushMatrixExSlot))(i);
                angle = 0;
                MtxTranslateVec(&position);
                MtxRotate(pitch, yaw, 0);
                for (i = 0; i < 17; i++) {
                    MtxSinCos(angle, &sine, &cosine);
                    angle += 0x1000;
                    D_00246560[i].x = sine * length;
                    D_00246560[i].y = cosine * length;
                    D_00246560[i].z = 0.0f;
                    *((f32 *) (&D_00246560[i].colour)) = 1.0f;
                }
                for (i = 0; i < 17; i++) {
                    MtxTransformFull(&D_00246560[i], &D_00246560[i]);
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
                (*((void (**)()) njDrawPolygonSlot))(D_00246560, i, 0, pitch);
                njPopMatrixEx();
                break;
            }
        }
    }
}
