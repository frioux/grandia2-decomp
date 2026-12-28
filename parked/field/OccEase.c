/* score 20. Case 2 uses other float registers for the negation. */
#include "common.h"
#include "slots.h"

f32 OccEase(s32 type, f32 t) {
    switch (type) {
    case 0:
        return t;
    case 1:
        return (f32)((double)(-cosf((f32)(t * 3.141592)) + 1.0f) * 0.5);
    case 2:
//{
        return -cosf((f32)(t * 1.570796)) + 1.0f;
//|
        { f32 r = -cosf((f32)(t * 1.570796)); return r + 1.0f; }
//|
        { f32 r = cosf((f32)(t * 1.570796)); return -r + 1.0f; }
//|
        { t = cosf((f32)(t * 1.570796)); return -t + 1.0f; }
//|
        return 1.0f - cosf((f32)(t * 1.570796));
//|
        { f32 one = 1.0f; return -cosf((f32)(t * 1.570796)) + one; }
//|
        { f32 r = cosf((f32)(t * 1.570796)); r = -r; return r + 1.0f; }
//}
    case 3:
        return sinf((f32)(t * 1.570796));
    }
    return t;
}
