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
extern u8 btlUnitMaskPtr[];
extern s32 func_014B1780(s32);
void func_014B0E90(s32 a0, s32 a1)
{
  s32 v8;
  ((struct 
  {
    u8 pad[0x8];
    s32 v;
  } *) a0)->v = (s32) ((u8 *) (&((struct 
  {
    u8 b[0x254];
  } *) (*((s32 *) btlUnitsPtr)))[a1]));
  if ((*((u32 *) (*((s32 *) btlUnitMaskPtr)))) & (1 << a1))
  {
    *((s32 *) a0) = 0;
    ((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) a0)->v = (s32) ((((f32) syRand()) / 32768.0f) * 48.0f);
    v8 = 0;
    while (((u32) v8) < 12)
    {
      func_014B1780((s32) ((u8 *) (&((struct 
      {
        u8 pad[12];
        struct 
        {
          u8 b[44];
        } e[1];
      } *) a0)->e[v8])));
      v8 = v8 + 1;
    }

    ((struct 
    {
      u8 pad[0x21c];
      s32 v;
    } *) a0)->v = 12;
    ((struct 
    {
      u8 pad[0x220];
      s32 v;
    } *) a0)->v = (s32) ((((f32) syRand()) / 32768.0f) * 256.0f);
    ((struct 
    {
      u8 pad[0x224];
      s32 v;
    } *) a0)->v = -0x100;
  }
  else
  {
    func_0010C048(a0, 138, 0);
  }
}

