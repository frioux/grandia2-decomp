#include "btl_slots.h"
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;
typedef unsigned long u64;
typedef float f32;
typedef int s128;
extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 D_017A0B80[];
extern s32 BtlMod17ACameraShot2();
extern s32 BtlMod17ACameraShot();
void FxMod17AUpdate(s32 a0)
{
  s32 v4;
  s32 v8;
  s32 vC;
  s32 v10;
  f32 v14;
  v4 = ((struct 
  {
    u8 pad[0x14];
    s32 v;
  } *) a0)->v;
  v8 = ((struct 
  {
    u8 pad[0x18];
    s32 v;
  } *) a0)->v;
  switch (((struct 
  {
    u8 pad[0x8];
    s32 v;
  } *) a0)->v)
  {
    case 0:
      CameraStart(0, 120, v8, BtlMod17ACameraShot2);
      UnitEffectSetState(*((s32 *) v8), 5);
      ((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v = 0;
      ((struct 
    {
      u8 pad[0x8];
      s32 v;
    } *) a0)->v++;

    case 1:
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v < 33)
    {
      vC = *((s32 *) btlUnitsPtr);
      v14 = 1.0f - (((f32) ((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a0)->v) / 32.0f);
      v10 = 0;
      while (v10 < 12)
      {
        ((struct 
        {
          u8 pad[0xc];
          f32 v;
        } *) vC)->v = v14;
        v10 = v10 + 1;
        vC = vC + 0x254;
      }

      ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) v8)->v = 1.0f;
    }
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v == 120)
    {
      BtlMovieInit();
    }
    else
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v == 128)
    {
      BtlMoviePlay(D_017A0B80, 2);
    }
    else
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v == 160)
    {
      ((s32 (*)(s32, s32)) ((struct 
      {
        u8 pad[0x28];
        s32 v;
      } *) (*((s32 *) (*((s32 *) (*((s32 *) btlMoviePlayerPtr)))))))->v)(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 0);
      movSetBrightness(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 255);
      movSetDarkness(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 0);
      movSetPosition(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 0.0f, 0.0f);
      movSetSize(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 6.4e+02f, 4.8e+02f);
      movSetDepth(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 3.6e+02f);
      *((s32 *) v4) = 0;
      movSetVertexColor(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 0, 0.0f, 1.0f, 1.0f, 1.0f);
      movSetVertexColor(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 1, 0.0f, 1.0f, 1.0f, 1.0f);
      movSetVertexColor(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 2, 0.0f, 1.0f, 1.0f, 1.0f);
      movSetVertexColor(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 3, 0.0f, 1.0f, 1.0f, 1.0f);
      movSetVisible(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 1);
      ((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a0)->v = 0;
      ((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a0)->v++;
    }
      break;

    case 2:
      if (((f32) ((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v) >= (156.0f - (((struct 
    {
      u8 pad[0x10];
      f32 v;
    } *) a0)->v * 2.0f)))
    {
      ((struct 
      {
        u8 pad[0x50];
        s32 v;
      } *) v8)->v++;
      ((struct 
      {
        u8 pad[0x54];
        s32 v;
      } *) v8)->v = 0;
      ((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a0)->v++;
    }

    case 3:
      *((f32 *) v4) = (*((f32 *) v4)) + 0.027777778f;
      if (1.0f < (*((f32 *) v4)))
    {
      *((f32 *) v4) = 1.0f;
    }
      EnvLightBlendColor(1.0f, 1.0f, 0.5f, 0.5f, *((f32 *) v4));
      EnvLightBlendDirection(njSin(((struct 
    {
      u8 pad[0xa8];
      s32 v;
    } *) v8)->v), 1.0f, njCos(((struct 
    {
      u8 pad[0xa8];
      s32 v;
    } *) v8)->v), *((f32 *) v4));
      EnvLightBlendIntensity(0.2f, *((f32 *) v4));
      movSetVertexColor(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 0, *((f32 *) v4), 1.0f, 1.0f, 1.0f);
      movSetVertexColor(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 1, *((f32 *) v4), 1.0f, 1.0f, 1.0f);
      movSetVertexColor(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 2, *((f32 *) v4), 1.0f, 1.0f, 1.0f);
      movSetVertexColor(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 3, *((f32 *) v4), 1.0f, 1.0f, 1.0f);
      break;

    case 4:
      ((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v = 0;
      ((struct 
    {
      u8 pad[0x8];
      s32 v;
    } *) a0)->v++;

    case 5:
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v >= 9)
    {
      movSetBlendMode(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 2);
      movSetDepth(*((s32 *) (*((s32 *) btlMoviePlayerPtr))), 1.0f);
      CameraStart(0, 0, v8, BtlMod17ACameraShot);
      ((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a0)->v++;
      ((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a0)->v = 0;
    }
      break;

    case 6:
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v == 1)
    {
      EnvLightBlendColor(1.0f, 1.0f, 0.5f, 0.5f, 0.0f);
      EnvLightBlendDirection(1.0f, 0.0f, 0.0f, 0.0f);
      EnvLightBlendIntensity(0.2f, 0.0f);
      v10 = *((s32 *) btlUnitsPtr);
      vC = 0;
      while (vC < 12)
      {
        ((struct 
        {
          u8 pad[0xc];
          f32 v;
        } *) v10)->v = 1.0f;
        vC = vC + 1;
        v10 = v10 + 0x254;
      }

    }
      if (!(*((s32 *) (*((s32 *) btlMoviePlayerPtr)))))
    {
      BtlMovieExit();
      ((struct 
      {
        u8 pad[0x50];
        s32 v;
      } *) v8)->v++;
      ((struct 
      {
        u8 pad[0x54];
        s32 v;
      } *) v8)->v = 0;
      BtlUnitHitAreaTargets(v8, 0);
      ((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a0)->v = 0;
      ((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a0)->v++;
    }
      break;

    case 7:
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v >= 129)
    {
      BattleFree(((struct 
      {
        u8 pad[0x14];
        s32 v;
      } *) a0)->v);
      *((s32 *) a0) = 0;
      ((struct 
      {
        u8 pad[0x50];
        s32 v;
      } *) v8)->v++;
      ((struct 
      {
        u8 pad[0x54];
        s32 v;
      } *) v8)->v = 0;
      CameraStart(1, 64, 0, 0);
    }
      break;

  }

}

