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
extern u8 D_00100414[];
extern u8 D_00100598[];
extern u8 D_00100920[];
extern u8 D_00100928[];
extern u8 D_00100A44[];
extern u8 D_00100A74[];
extern u8 D_00100A98[];
extern u8 D_00101970[];
extern u8 D_00108114[];
extern u8 D_001082F8[];
extern u8 D_00108314[];
extern u8 D_00108338[];
extern s32 func_01481EA0(s32, f32, s32);
extern s32 func_014844F8(f32);
void func_014806B0(s32 a0, s32 a1)
{
  s32 v8;
  s32 vC;
  f32 v10;
  s32 v14;
  f32 v18;
  s32 pad1C;
  u8 v20[0x40];
  s32 v60;
  u32 v64;
  s32 v68;
  s32 v6C;
  f32 v70;
  v64 = 0;
  v60 = *((s32 *) (*((s32 *) D_00108338)));
  while (v60)
  {
    if (v60 & 1)
    {
      v64 = v64 + 1;
    }
    v60 = ((u32) v60) >> 1;
  }

  ((struct 
  {
    u8 pad[0x60];
    s32 v;
  } *) a0)->v = (1 << v64) - 1;
  v64 = func_014844F8(((v64 >= 0) ? ((f32) v64) : (((f32) ((v64 & 1) | (((u32) v64) >> 1))) * 2.0f)) * (((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f));
  v60 = *((s32 *) (*((s32 *) D_00108338)));
  v8 = *((s32 *) D_001082F8);
  for (;;)
  {
    if (v60 & 1)
    {
      if (!v64)
      {
        break;
      }
      else
      {
        v64 = v64 - 1;
      }
    }
    v60 = ((u32) v60) >> 1;
    v8 = v8 + 0x254;
  }

  *((s32 *) a0) = 0;
  ((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a0)->v = 0;
  ((struct 
  {
    u8 pad[0x8];
    f32 v;
  } *) a0)->v = 1.0f;
  (*((s32 (**)(s32)) D_00100A98))((u8 *) v20);
  (*((s32 (**)(s32, f32, f32, f32)) D_00100A74))((u8 *) v20, ((struct 
  {
    u8 pad[0x20];
    f32 v;
  } *) (*((s32 *) D_00108314)))->v, ((struct 
  {
    u8 pad[0x24];
    f32 v;
  } *) (*((s32 *) D_00108314)))->v, ((struct 
  {
    u8 pad[0x28];
    f32 v;
  } *) (*((s32 *) D_00108314)))->v);
  (*((s32 (**)(s32, s32, s32, s32)) D_00100920))((u8 *) v20, ((struct 
  {
    u8 pad[0x2c];
    s32 v;
  } *) (*((s32 *) D_00108314)))->v, ((struct 
  {
    u8 pad[0x30];
    s32 v;
  } *) (*((s32 *) D_00108314)))->v, ((struct 
  {
    u8 pad[0x34];
    s32 v;
  } *) (*((s32 *) D_00108314)))->v);
  (*((s32 (**)(s32, s32)) D_00100928))((u8 *) v20, (s32) ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 65536.0f));
  v10 = ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 3e+02f) + 1.8e+02f;
  v14 = 0;
  v18 = (-(((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f)) * 5e+02f;
  (*((s32 (**)(s32, s32, s32)) D_00100414))((u8 *) v20, (u8 *) (&v10), a0 + 12);
  v68 = (s32) ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 16384.0f);
  v6C = (s32) ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 65536.0f);
  v70 = ((struct 
  {
    u8 pad[0x70];
    f32 v;
  } *) v8)->v * (((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f);
  vC = (*((s32 (**)(s32, s32)) D_00108114))(*((s32 *) v8), 1);
  ((struct 
  {
    u8 pad[0x18];
    f32 v;
  } *) a0)->v = (*((f32 *) vC)) + (((*((f32 (**)(s32)) D_00100598))(v68) * (*((f32 (**)(s32)) D_00100598))(v6C)) * v70);
  ((struct 
  {
    u8 pad[0x1c];
    f32 v;
  } *) a0)->v = (((struct 
  {
    u8 pad[0x4];
    f32 v;
  } *) vC)->v + ((*((f32 (**)(s32)) D_00100A44))(v6C) * v70)) + 5e+01f;
  ((struct 
  {
    u8 pad[0x20];
    f32 v;
  } *) a0)->v = ((struct 
  {
    u8 pad[0x8];
    f32 v;
  } *) vC)->v + ((*((f32 (**)(s32)) D_00100598))(v68) * (*((f32 (**)(s32)) D_00100A44))(v6C));
  ((struct 
  {
    u8 pad[0x24];
    f32 v;
  } *) a0)->v = ((struct 
  {
    u8 pad[0x18];
    f32 v;
  } *) a0)->v + (((struct 
  {
    u8 pad[0x18];
    f32 v;
  } *) a0)->v - ((struct 
  {
    u8 pad[0xc];
    f32 v;
  } *) a0)->v);
  ((struct 
  {
    u8 pad[0x28];
    f32 v;
  } *) a0)->v = ((struct 
  {
    u8 pad[0x10];
    f32 v;
  } *) a0)->v;
  ((struct 
  {
    u8 pad[0x2c];
    f32 v;
  } *) a0)->v = ((struct 
  {
    u8 pad[0x20];
    f32 v;
  } *) a0)->v + (((struct 
  {
    u8 pad[0x20];
    f32 v;
  } *) a0)->v - ((struct 
  {
    u8 pad[0x14];
    f32 v;
  } *) a0)->v);
  ((struct 
  {
    u8 pad[0x48];
    s32 v;
  } *) a0)->v = (s32) ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 65536.0f);
  ((struct 
  {
    u8 pad[0x4c];
    s32 v;
  } *) a0)->v = (s32) ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 65536.0f);
  ((struct 
  {
    u8 pad[0x50];
    s32 v;
  } *) a0)->v = ((s32) ((((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 2.0f) - 1.0f) * 28.800001f)) + 72;
  if ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) < 0.5f)
  {
    ((struct 
    {
      u8 pad[0x50];
      s32 v;
    } *) a0)->v = -((struct 
    {
      u8 pad[0x50];
      s32 v;
    } *) a0)->v;
  }
  ((struct 
  {
    u8 pad[0x54];
    f32 v;
  } *) a0)->v = ((((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 2.0f) - 1.0f) * 0.7f) + 1.0f;
  ((struct 
  {
    u8 pad[0x58];
    s32 v;
  } *) a0)->v = 0;
  ((struct 
  {
    u8 pad[0x5c];
    f32 v;
  } *) a0)->v = ((((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 2.0f) - 1.0f) * 0.0055500004f) + 0.016666668f;
  func_01481EA0(a0, ((struct 
  {
    u8 pad[0x58];
    f32 v;
  } *) a0)->v, a0 + 48);
  func_01481EA0(a0, ((struct 
  {
    u8 pad[0x58];
    f32 v;
  } *) a0)->v + ((struct 
  {
    u8 pad[0x5c];
    f32 v;
  } *) a0)->v, a0 + 60);
  ((struct 
  {
    u8 pad[0x3c];
    f32 v;
  } *) a0)->v = ((struct 
  {
    u8 pad[0x3c];
    f32 v;
  } *) a0)->v - ((struct 
  {
    u8 pad[0x30];
    f32 v;
  } *) a0)->v;
  ((struct 
  {
    u8 pad[0x40];
    f32 v;
  } *) a0)->v = ((struct 
  {
    u8 pad[0x40];
    f32 v;
  } *) a0)->v - ((struct 
  {
    u8 pad[0x34];
    f32 v;
  } *) a0)->v;
  ((struct 
  {
    u8 pad[0x44];
    f32 v;
  } *) a0)->v = ((struct 
  {
    u8 pad[0x44];
    f32 v;
  } *) a0)->v - ((struct 
  {
    u8 pad[0x38];
    f32 v;
  } *) a0)->v;
}

