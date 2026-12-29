#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} S2252C8Vert;

typedef struct {
    s8 active;
    u8 pad1[7];
} S23B188;

typedef struct {
    u8 pad0[0xC];
    f32 x;
    f32 y;
    f32 z;
} S23B184;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S249738;

extern s32 gFldRainDropCount;
extern S23B188 *gFldRainDropFlags;
extern S23B184 *gFldRainDrops;
extern S249738 gFldRainSplashCorners[4];
extern void FldRainDropQuadBuild(void);

void FldRainDraw(void) {
    S2252C8Vert v[4];
    s32 drawn = 0;
    s32 i = 0;

    S249738 *pos;

    FldRainDropQuadBuild();
    njSetTextureNumG(0x1000);
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].color = 0x7FFFFFFF;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[1].color = 0x7FFFFFFF;
    v[2].u = 1.0f;
    v[2].v = 0.0f;
    v[2].color = 0x7FFFFFFF;
    v[3].u = 1.0f;
    v[3].v = 1.0f;
    v[3].color = 0x7FFFFFFF;
    for (; i < gFldRainDropCount; i++) {
        if (gFldRainDropFlags[i].active != 0) {
            pos = (S249738 *)&gFldRainDrops[i].x;
            v[0].x = pos->x + gFldRainSplashCorners[0].x;
            v[0].y = pos->y + gFldRainSplashCorners[0].y;
            v[0].z = pos->z + gFldRainSplashCorners[0].z;
            v[1].x = pos->x + gFldRainSplashCorners[1].x;
            v[1].y = pos->y + gFldRainSplashCorners[1].y;
            v[1].z = pos->z + gFldRainSplashCorners[1].z;
            v[2].x = pos->x + gFldRainSplashCorners[2].x;
            v[2].y = pos->y + gFldRainSplashCorners[2].y;
            v[2].z = pos->z + gFldRainSplashCorners[2].z;
            v[3].x = pos->x + gFldRainSplashCorners[3].x;
            v[3].y = pos->y + gFldRainSplashCorners[3].y;
            v[3].z = pos->z + gFldRainSplashCorners[3].z;
            drawn++;
            njDrawTexture3D(v, 4, 0);
            if (drawn >= 0x11) {
                break;
            }
        }
    }
}
