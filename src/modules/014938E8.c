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
extern s32 FxMod149Spawn2(s32, s32, s32, f32);
extern s32 FxMod149Spawn3(s32, s32);
extern s32 FxMod149Spawn4(s32, s32);
void func_014938E8(s32 a0, s32 a1)
{
  s32 v8;
  s32 vC;
  s32 v10;
  s32 pad14;
  s32 pad18;
  s32 pad1C;
  f32 v20;
  s32 v24;
  f32 v28;
  s32 pad2C;
  f32 v30;
  f32 v34;
  f32 v38;
  v8 = a0 + 0x6edc;
  vC = 0;
  while (vC < 12)
  {
    if (0.0f <= (*((f32 *) v8)))
    {
      if (!((struct 
      {
        u8 pad[0x4];
        s32 v;
      } *) v8)->v)
      {
        if ((*((f32 *) v8)) < njSqrt(((((struct 
        {
          u8 pad[0x4];
          f32 v;
        } *) a0)->v - ((struct 
        {
          u8 pad[0x10];
          f32 v;
        } *) a0)->v) * (((struct 
        {
          u8 pad[0x4];
          f32 v;
        } *) a0)->v - ((struct 
        {
          u8 pad[0x10];
          f32 v;
        } *) a0)->v)) + ((((struct 
        {
          u8 pad[0xc];
          f32 v;
        } *) a0)->v - ((struct 
        {
          u8 pad[0x18];
          f32 v;
        } *) a0)->v) * (((struct 
        {
          u8 pad[0xc];
          f32 v;
        } *) a0)->v - ((struct 
        {
          u8 pad[0x18];
          f32 v;
        } *) a0)->v))))
        {
          v10 = (s32) ((u8 *) (&((struct 
          {
            u8 b[0x254];
          } *) (*((s32 *) btlUnitsPtr)))[vC]));
          BtlHitResolve(((struct 
          {
            u8 pad[0x18];
            s32 v;
          } *) a1)->v, v10, (s32) ((((double) atan2f(((struct 
          {
            u8 pad[0x10];
            f32 v;
          } *) a0)->v - ((struct 
          {
            u8 pad[0x80];
            f32 v;
          } *) v10)->v, ((struct 
          {
            u8 pad[0x18];
            f32 v;
          } *) a0)->v - ((struct 
          {
            u8 pad[0x88];
            f32 v;
          } *) v10)->v)) * 65536.0) / 6.283184));
          SePlayHeld(0x5ae, v10 + 128);
          if (((struct 
          {
            u8 pad[0x3c];
            s32 v;
          } *) a0)->v <= 0)
          {
            ((struct 
            {
              u8 pad[0x4];
              s32 v;
            } *) v8)->v++;
            ((struct 
            {
              u8 pad[0x8];
              f32 v;
            } *) v8)->v = ((struct 
            {
              u8 pad[0x80];
              f32 v;
            } *) v10)->v;
            ((struct 
            {
              u8 pad[0xc];
              f32 v;
            } *) v8)->v = ((struct 
            {
              u8 pad[0x88];
              f32 v;
            } *) v10)->v;
            ((struct 
            {
              u8 pad[0x3c];
              s32 v;
            } *) a0)->v = 8;
          }
          else
          {
            *((f32 *) v8) = -1.0f;
          }
        }
      }
      else
      {
        if (((struct 
        {
          u8 pad[0x4];
          s32 v;
        } *) v8)->v < 9)
        {
          v20 = ((struct 
          {
            u8 pad[0x8];
            f32 v;
          } *) v8)->v;
          v24 = 0;
          v28 = ((struct 
          {
            u8 pad[0xc];
            f32 v;
          } *) v8)->v;
          if (((struct 
          {
            u8 pad[0x4];
            s32 v;
          } *) v8)->v == 1)
          {
            v10 = 0;
            while (v10 < 32)
            {
              FxMod149Spawn2(a0, (u8 *) (&v20), (s32) ((((f32) v10) + ((((f32) syRand()) / 32768.0f) * 0.5f)) * 2048.0f), ((((f32) syRand()) / 32768.0f) * 4.0f) + 2e+01f);
              v10 = v10 + 1;
            }

          }
          FxMod149Spawn3(a0, (u8 *) (&v20));
          FxMod149Spawn3(a0, (u8 *) (&v20));
          FxMod149Spawn3(a0, (u8 *) (&v20));
        }
        if (((struct 
        {
          u8 pad[0x4];
          s32 v;
        } *) v8)->v >= 5)
        {
          if (((struct 
          {
            u8 pad[0x4];
            s32 v;
          } *) v8)->v < 13)
          {
            v30 = ((struct 
            {
              u8 pad[0x8];
              f32 v;
            } *) v8)->v;
            v34 = 2e+02f;
            v38 = ((struct 
            {
              u8 pad[0xc];
              f32 v;
            } *) v8)->v;
            FxMod149Spawn4(a0, (u8 *) (&v30));
            FxMod149Spawn4(a0, (u8 *) (&v30));
            FxMod149Spawn4(a0, (u8 *) (&v30));
          }
          else
          {
            *((f32 *) v8) = -1.0f;
          }
        }
        ((struct 
        {
          u8 pad[0x4];
          s32 v;
        } *) v8)->v++;
      }
    }
    vC = vC + 1;
    v8 = v8 + 16;
  }

  if (((struct 
  {
    u8 pad[0x3c];
    s32 v;
  } *) a0)->v > 0)
  {
    ((struct 
    {
      u8 pad[0x3c];
      s32 v;
    } *) a0)->v--;
  }
}

