#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u8 pad0[0x14];
    Vec3f target;
    Vec3f offset;           /* the eye */
} CameraShot;
extern CameraShot btlCameraShot;

/* Puts the 3D sound listener at the camera, facing what it looks at. */
void SoundListenerFromCamera(void) {
    Vec3f eye;
    f32 facing[4];
    Vec3f direction;

    direction.x = btlCameraShot.offset.x - btlCameraShot.target.x;
    direction.y = btlCameraShot.offset.y - btlCameraShot.target.y;
    direction.z = btlCameraShot.offset.z - btlCameraShot.target.z;
    eye.x = btlCameraShot.offset.x;
    eye.y = btlCameraShot.offset.y;
    eye.z = btlCameraShot.offset.z;
    njUnitVector(&direction);
    facing[0] = direction.x;
    facing[1] = direction.y;
    facing[2] = direction.z;
    facing[3] = 0.0f;
    (*(void (**)(Vec3f *, f32 *))sdSetListener_3Slot)(&eye, facing);
}
