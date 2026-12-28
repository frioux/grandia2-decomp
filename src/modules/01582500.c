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
void func_01582500(s32 a0, s32 a1, s32 a2)
{
  s32 vC;
  s32 v10;
  s32 pad14;
  s32 pad18;
  s32 pad1C;
  s16 v20;
  s16 v22;
  s16 v24;
  s16 v26;
  s16 v28;
  s16 v2A;
  s16 v2C;
  s16 v2E;
  s16 v30;
  s16 v32;
  s32 pad34;
  s32 pad38;
  s32 pad3C;
  f32 v40;
  f32 v44;
  f32 v48;
  f32 v4C;
  f32 v50;
  s32 v54;
  s32 v58;
  s32 v5C;
  f32 v60;
  f32 v64;
  f32 v68;
  f32 v6C;
  f32 v70;
  f32 v74;
  f32 v78;
  njControl3D(16);
  njColorBlendingMode(0, 8);
  njColorBlendingMode(1, 10);
  v60 = (v64 = (v68 = (v6C = 1.0f)));
  njSetConstantMaterial((u8 *) (&v60));
  v20 = (v22 = (s16) ((struct 
  {
    u8 pad[0xa0];
    f32 v;
  } *) a2)->v);
  v24 = (v26 = v20 >> 1);
  v2A = 0;
  v28 = 0;
  v2E = 255;
  v2C = 255;
  v32 = 0;
  v58 = a1 + 0x354;
  v5C = (u8 *) (&v20);
  v4C = (v50 = 1.0f);
  vC = a1 + 0x488;
  v10 = a1 + 0x5c8;
  while (((u32) vC) < v10)
  {
    if (!(((*((s32 *) vC)) < 0) || (!(((*((s32 *) vC)) >> 1) < 48))))
    {
      v30 = (*((s32 *) vC)) >> 1;
      v70 = ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) vC)->v - ((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) (*((s32 *) btlCameraShotPtr)))->v;
      v74 = ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) vC)->v - ((struct 
      {
        u8 pad[0x24];
        f32 v;
      } *) (*((s32 *) btlCameraShotPtr)))->v;
      v78 = ((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) vC)->v - ((struct 
      {
        u8 pad[0x28];
        f32 v;
      } *) (*((s32 *) btlCameraShotPtr)))->v;
      njUnitVector((u8 *) (&v70));
      v40 = ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) vC)->v - (v70 * ((struct 
      {
        u8 pad[0xa0];
        f32 v;
      } *) a2)->v);
      v44 = ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) vC)->v - (v74 * ((struct 
      {
        u8 pad[0xa0];
        f32 v;
      } *) a2)->v);
      v48 = ((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) vC)->v - (v78 * ((struct 
      {
        u8 pad[0xa0];
        f32 v;
      } *) a2)->v);
      v54 = ((struct 
      {
        u8 pad[0x4];
        s32 v;
      } *) vC)->v;
      njDrawSprite3D((u8 *) (&v40), 0, 51);
    }
    vC = vC + 20;
  }

}

