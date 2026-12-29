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
void func_01170F18(s32 a0)
{
  s32 v4;
  s32 pad8;
  s32 padC;
  f32 v10;
  f32 v14;
  f32 v18;
  f32 v1C;
  s32 v20;
  s32 v24;
  s32 v28;
  v4 = ((struct 
  {
    u8 pad[0x118];
    s32 v;
  } *) a0)->v;
  if (0.0f < ((struct 
  {
    u8 pad[0x4c];
    f32 v;
  } *) v4)->v)
  {
    njSetTexture(((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) v4)->v);
    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    ((struct 
    {
      u8 pad[0x8];
      f32 v;
    } *) (*((s32 *) v4)))->v = ((struct 
    {
      u8 pad[0x40];
      f32 v;
    } *) v4)->v;
    ((struct 
    {
      u8 pad[0xc];
      f32 v;
    } *) (*((s32 *) v4)))->v = ((struct 
    {
      u8 pad[0x44];
      f32 v;
    } *) v4)->v;
    ((struct 
    {
      u8 pad[0x10];
      f32 v;
    } *) (*((s32 *) v4)))->v = ((struct 
    {
      u8 pad[0x48];
      f32 v;
    } *) v4)->v;
    ((struct 
    {
      u8 pad[0x14];
      s32 v;
    } *) (*((s32 *) v4)))->v = ((struct 
    {
      u8 pad[0x3c];
      s32 v;
    } *) v4)->v;
    ((struct 
    {
      u8 pad[0x20];
      f32 v;
    } *) (*((s32 *) v4)))->v = (((struct 
    {
      u8 pad[0x24];
      f32 v;
    } *) (*((s32 *) v4)))->v = ((1.0f - ((struct 
    {
      u8 pad[0x4c];
      f32 v;
    } *) v4)->v) * 8.0f) + 1.0f);
    ((struct 
    {
      u8 pad[0x28];
      f32 v;
    } *) (*((s32 *) v4)))->v = ((struct 
    {
      u8 pad[0x4c];
      f32 v;
    } *) v4)->v * ((struct 
    {
      u8 pad[0x4c];
      f32 v;
    } *) v4)->v;
    v10 = ((struct 
    {
      u8 pad[0x4c];
      f32 v;
    } *) v4)->v - 1.0f;
    v14 = (v18 = (v1C = 0.0f));
    njSetConstantMaterial((u8 *) (&v10));
    DrawViewSet(1);
    njCnkEasyDrawObject(*((s32 *) v4));
    DrawViewSet(0);
    v10 = (v14 = (v18 = (v1C = 1.0f)));
    njSetConstantMaterial((u8 *) (&v10));
    njControl3D(0x100);
  }
  njColorBlendingMode(0, 8);
  njColorBlendingMode(1, 10);
  njFogDisable();
  if (0.0f < ((struct 
  {
    u8 pad[0x60];
    f32 v;
  } *) v4)->v)
  {
    BtlKeyListAlloc12((u8 *) (&v20), 4);
    njSetTexture(v4 + 20);
    njSetTextureNum(0);
    *((u32 *) v24) = 0xffffffff;
    ((struct 
    {
      u8 pad[0x3];
      s8 v;
    } *) v24)->v = (s32) (((struct 
    {
      u8 pad[0x60];
      f32 v;
    } *) v4)->v * 255.0f);
    *((s32 *) (v24 + 4)) = (*((s32 *) (v24 + 8)) = (*((s32 *) (v24 + 12)) = *((s32 *) v24)));
    *((s16 *) v28) = 0;
    ((struct 
    {
      u8 pad[0x2];
      s16 v;
    } *) v28)->v = 0;
    *((s16 *) (v28 + 4)) = 255;
    ((struct 
    {
      u8 pad[0x2];
      s16 v;
    } *) (v28 + 4))->v = 0;
    *((s16 *) (v28 + 8)) = 0;
    ((struct 
    {
      u8 pad[0x2];
      s16 v;
    } *) (v28 + 8))->v = 255;
    *((s16 *) (v28 + 12)) = 255;
    ((struct 
    {
      u8 pad[0x2];
      s16 v;
    } *) (v28 + 12))->v = 255;
    ((struct 
    {
      u8 pad[0x4];
      f32 v;
    } *) v20)->v = (((struct 
    {
      u8 pad[0x4];
      f32 v;
    } *) (v20 + 12))->v = (((struct 
    {
      u8 pad[0x4];
      f32 v;
    } *) (v20 + 24))->v = (((struct 
    {
      u8 pad[0x4];
      f32 v;
    } *) (v20 + 36))->v = 0.4f)));
    *((f32 *) v20) = ((struct 
    {
      u8 pad[0x40];
      f32 v;
    } *) v4)->v - (((struct 
    {
      u8 pad[0x5c];
      f32 v;
    } *) v4)->v * 1e+02f);
    ((struct 
    {
      u8 pad[0x8];
      f32 v;
    } *) v20)->v = ((struct 
    {
      u8 pad[0x48];
      f32 v;
    } *) v4)->v - (((struct 
    {
      u8 pad[0x5c];
      f32 v;
    } *) v4)->v * 1e+02f);
    *((f32 *) (v20 + 12)) = ((struct 
    {
      u8 pad[0x40];
      f32 v;
    } *) v4)->v + (((struct 
    {
      u8 pad[0x5c];
      f32 v;
    } *) v4)->v * 1e+02f);
    ((struct 
    {
      u8 pad[0x8];
      f32 v;
    } *) (v20 + 12))->v = ((struct 
    {
      u8 pad[0x48];
      f32 v;
    } *) v4)->v - (((struct 
    {
      u8 pad[0x5c];
      f32 v;
    } *) v4)->v * 1e+02f);
    *((f32 *) (v20 + 24)) = ((struct 
    {
      u8 pad[0x40];
      f32 v;
    } *) v4)->v - (((struct 
    {
      u8 pad[0x5c];
      f32 v;
    } *) v4)->v * 1e+02f);
    ((struct 
    {
      u8 pad[0x8];
      f32 v;
    } *) (v20 + 24))->v = ((struct 
    {
      u8 pad[0x48];
      f32 v;
    } *) v4)->v + (((struct 
    {
      u8 pad[0x5c];
      f32 v;
    } *) v4)->v * 1e+02f);
    *((f32 *) (v20 + 36)) = ((struct 
    {
      u8 pad[0x40];
      f32 v;
    } *) v4)->v + (((struct 
    {
      u8 pad[0x5c];
      f32 v;
    } *) v4)->v * 1e+02f);
    ((struct 
    {
      u8 pad[0x8];
      f32 v;
    } *) (v20 + 36))->v = ((struct 
    {
      u8 pad[0x48];
      f32 v;
    } *) v4)->v + (((struct 
    {
      u8 pad[0x5c];
      f32 v;
    } *) v4)->v * 1e+02f);
    njDrawTriangle3D((u8 *) (&v20), 2, 0x80000062);
    BtlKeyListFree12((u8 *) (&v20));
  }
  njColorBlendingMode(0, 8);
  njColorBlendingMode(1, 6);
  njFogEnable();
}

