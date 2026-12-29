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
extern u8 btlCameraShotPtr[];
void func_011C3E20(s32 a0, s32 a1)
{
  s32 v8;
  s32 vC;
  f32 v10;
  f32 v14;
  f32 v18;
  s32 pad1C;
  s32 v20;
  s32 pad24;
  s32 pad28;
  s32 pad2C;
  f32 v30;
  f32 v34;
  f32 v38;
  f32 v3C;
  f32 v40;
  f32 v44;
  f32 v48;
  f32 v4C;
  v20 = a1 + 0x160;
  if (0.0f < ((struct 
  {
    u8 pad[0x2c];
    f32 v;
  } *) v20)->v)
  {
    v8 = ((struct 
    {
      u8 pad[0x10];
      s32 v;
    } *) a1)->v;
    vC = ((struct 
    {
      u8 pad[0x18];
      s32 v;
    } *) a1)->v;
    ((struct 
    {
      u8 pad[0x3c];
      s32 v;
    } *) v20)->v = ((struct 
    {
      u8 pad[0x3c];
      s32 v;
    } *) v20)->v - 60;
    ((struct 
    {
      u8 pad[0x40];
      s32 v;
    } *) v20)->v = ((struct 
    {
      u8 pad[0x40];
      s32 v;
    } *) v20)->v + 106;
    ((struct 
    {
      u8 pad[0x1c];
      s32 v;
    } *) v8)->v = ((struct 
    {
      u8 pad[0x3c];
      s32 v;
    } *) v20)->v;
    ((struct 
    {
      u8 pad[0x1c];
      s32 v;
    } *) vC)->v = ((struct 
    {
      u8 pad[0x40];
      s32 v;
    } *) v20)->v;
    njSetConstantAttr(0xffffffff, 0x1800);
    njControl3D(0x810);
    v34 = (v38 = (v3C = 1.0f));
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v40 = 1.0f - (((struct 
    {
      u8 pad[0x30];
      f32 v;
    } *) v20)->v / ((struct 
    {
      u8 pad[0x20];
      f32 v;
    } *) v20)->v);
    v48 = 2e+02f / ((struct 
    {
      u8 pad[0x20];
      f32 v;
    } *) v20)->v;
    v44 = ((struct 
    {
      u8 pad[0x30];
      f32 v;
    } *) v20)->v;
    while (v44 > ((struct 
    {
      u8 pad[0x38];
      f32 v;
    } *) v20)->v)
    {
      ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) v8)->v = (((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) vC)->v = ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) v20)->v + (((struct 
      {
        u8 pad[0x14];
        f32 v;
      } *) v20)->v * v44));
      ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) v8)->v = (((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) vC)->v = ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) v20)->v + (((struct 
      {
        u8 pad[0x18];
        f32 v;
      } *) v20)->v * v44));
      ((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) v8)->v = (((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) vC)->v = ((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) v20)->v + (((struct 
      {
        u8 pad[0x1c];
        f32 v;
      } *) v20)->v * v44));
      ((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) v8)->v = (((struct 
      {
        u8 pad[0x24];
        f32 v;
      } *) v8)->v = (((struct 
      {
        u8 pad[0x28];
        f32 v;
      } *) v8)->v = (((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) vC)->v = (((struct 
      {
        u8 pad[0x24];
        f32 v;
      } *) vC)->v = (((struct 
      {
        u8 pad[0x28];
        f32 v;
      } *) vC)->v = 1.0f - ((1.0f - v40) * (-1.5f)))))));
      ((struct 
      {
        u8 pad[0x14];
        s32 v;
      } *) v8)->v = (((struct 
      {
        u8 pad[0x14];
        s32 v;
      } *) vC)->v = ((struct 
      {
        u8 pad[0x24];
        s32 v;
      } *) v20)->v);
      ((struct 
      {
        u8 pad[0x18];
        s32 v;
      } *) v8)->v = (((struct 
      {
        u8 pad[0x18];
        s32 v;
      } *) vC)->v = ((struct 
      {
        u8 pad[0x28];
        s32 v;
      } *) v20)->v);
      if (v44 > ((struct 
      {
        u8 pad[0x34];
        f32 v;
      } *) v20)->v)
      {
        v30 = ((((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v20)->v - v44) / (((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v20)->v - ((struct 
        {
          u8 pad[0x34];
          f32 v;
        } *) v20)->v)) * ((struct 
        {
          u8 pad[0x2c];
          f32 v;
        } *) v20)->v;
      }
      else
      {
        v30 = ((struct 
        {
          u8 pad[0x2c];
          f32 v;
        } *) v20)->v;
      }
      njSetConstantMaterial((u8 *) (&v30));
      v10 = ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) v8)->v - ((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) (*((s32 *) btlCameraShotPtr)))->v;
      v14 = ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) v8)->v - ((struct 
      {
        u8 pad[0x24];
        f32 v;
      } *) (*((s32 *) btlCameraShotPtr)))->v;
      v18 = ((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) v8)->v - ((struct 
      {
        u8 pad[0x28];
        f32 v;
      } *) (*((s32 *) btlCameraShotPtr)))->v;
      njUnitVector((u8 *) (&v10));
      v4C = ((struct 
      {
        u8 pad[0x2c];
        f32 v;
      } *) v20)->v / ((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) v8)->v;
      njCnkSetEasyMultiLight(3);
      njCnkSetEasyMultiLightSwitch(1, 0);
      njCnkSetEasyMultiLightSwitch(2, 1);
      njCnkSetEasyMultiLightSwitch(3, 1);
      njCnkSetEasyMultiLightPoint(2, ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) v8)->v + (v10 * 4096.0f), ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) v8)->v + (v14 * 4096.0f), ((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) v8)->v + (v18 * 4096.0f));
      njCnkSetEasyMultiLightPoint(3, ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) v8)->v - (v10 * 4096.0f), ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) v8)->v - (v14 * 4096.0f), ((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) v8)->v - (v18 * 4096.0f));
      njCnkSetEasyMultiLightColor(2, v4C, v4C, v4C);
      njCnkSetEasyMultiLightColor(3, v4C, v4C, v4C);
      njCnkSetEasyMultiLightRange(2, 8192.0f, 8192.0f);
      njCnkSetEasyMultiLightRange(3, 8192.0f, 8192.0f);
      njCnkSetEasyMultiAmbient(0.5f, 0.5f, 0.5f);
      njCnkSetEasyMultiLightMatrices();
      njSetTexture(((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a1)->v);
      njCnkEasyMultiDrawObject(v8);
      njSetTexture(((struct 
      {
        u8 pad[0x14];
        s32 v;
      } *) a1)->v);
      njCnkEasyMultiDrawObject(vC);
      v40 = v40 + v48;
      v44 = v44 - 2e+02f;
    }

  }
}

