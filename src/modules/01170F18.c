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
extern u8 D_00100478[];
extern u8 D_00100588[];
extern u8 D_00100594[];
extern u8 D_0010064C[];
extern u8 D_0010066C[];
extern u8 D_00100670[];
extern u8 D_0010097C[];
extern u8 D_00100980[];
extern u8 D_00100A14[];
extern u8 D_00100A24[];
extern u8 D_001080E8[];
extern u8 D_00108174[];
extern u8 D_00108178[];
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
    (*((s32 (**)(s32)) D_00100A14))(((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) v4)->v);
    (*((s32 (**)(s32)) D_00100594))(0x920);
    (*((s32 (**)(u32, s32)) D_0010097C))(0xffffffff, 0x800);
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
    (*((s32 (**)(s32)) D_00100980))((u8 *) (&v10));
    (*((s32 (**)(s32)) D_001080E8))(1);
    (*((s32 (**)(s32)) D_00100478))(*((s32 *) v4));
    (*((s32 (**)(s32)) D_001080E8))(0);
    v10 = (v14 = (v18 = (v1C = 1.0f)));
    (*((s32 (**)(s32)) D_00100980))((u8 *) (&v10));
    (*((s32 (**)(s32)) D_00100594))(0x100);
  }
  (*((s32 (**)(s32, s32)) D_00100588))(0, 8);
  (*((s32 (**)(s32, s32)) D_00100588))(1, 10);
  (*((s32 (**)(void)) D_0010066C))();
  if (0.0f < ((struct 
  {
    u8 pad[0x60];
    f32 v;
  } *) v4)->v)
  {
    (*((s32 (**)(s32, s32)) D_00108174))((u8 *) (&v20), 4);
    (*((s32 (**)(s32)) D_00100A14))(v4 + 20);
    (*((s32 (**)(s32)) D_00100A24))(0);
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
    (*((s32 (**)(s32, s32, u32)) D_0010064C))((u8 *) (&v20), 2, 0x80000062);
    (*((s32 (**)(s32)) D_00108178))((u8 *) (&v20));
  }
  (*((s32 (**)(s32, s32)) D_00100588))(0, 8);
  (*((s32 (**)(s32, s32)) D_00100588))(1, 6);
  (*((s32 (**)(void)) D_00100670))();
}

