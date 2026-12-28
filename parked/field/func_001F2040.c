/* score 20. Case 2 uses other float registers for the negation. */
#include "common.h"

f32 func_001F2040(s32 type, f32 t) {
    switch (type) {
    case 0:
        return t;
    case 1:
        return (f32)((double)(-(*(f32 (**)(f32))0x10192C)((f32)(t * 3.141592)) + 1.0f) * 0.5);
    case 2:
//{
        return -(*(f32 (**)(f32))0x10192C)((f32)(t * 1.570796)) + 1.0f;
//|
        { f32 r = -(*(f32 (**)(f32))0x10192C)((f32)(t * 1.570796)); return r + 1.0f; }
//|
        { f32 r = (*(f32 (**)(f32))0x10192C)((f32)(t * 1.570796)); return -r + 1.0f; }
//|
        { t = (*(f32 (**)(f32))0x10192C)((f32)(t * 1.570796)); return -t + 1.0f; }
//|
        return 1.0f - (*(f32 (**)(f32))0x10192C)((f32)(t * 1.570796));
//|
        { f32 one = 1.0f; return -(*(f32 (**)(f32))0x10192C)((f32)(t * 1.570796)) + one; }
//|
        { f32 r = (*(f32 (**)(f32))0x10192C)((f32)(t * 1.570796)); r = -r; return r + 1.0f; }
//}
    case 3:
        return (*(f32 (**)(f32))0x101978)((f32)(t * 1.570796));
    }
    return t;
}
