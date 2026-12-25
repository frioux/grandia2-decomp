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
extern u8 D_00100490[];
extern u8 D_001004E4[];
extern u8 D_001004E8[];
extern u8 D_001004EC[];
extern u8 D_001004F0[];
extern u8 D_001004F4[];
extern u8 D_001004F8[];
extern u8 D_001004FC[];
extern u8 D_00100588[];
extern u8 D_00100594[];
extern u8 D_0010097C[];
extern u8 D_00100980[];
extern u8 D_00100A14[];
extern u8 D_00100AA4[];
extern u8 D_00108314[];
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
    (*((s32 (**)(u32, s32)) D_0010097C))(0xffffffff, 0x1800);
    (*((s32 (**)(s32)) D_00100594))(0x810);
    v34 = (v38 = (v3C = 1.0f));
    (*((s32 (**)(s32, s32)) D_00100588))(0, 8);
    (*((s32 (**)(s32, s32)) D_00100588))(1, 6);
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
      (*((s32 (**)(s32)) D_00100980))((u8 *) (&v30));
      v10 = ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) v8)->v - ((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) (*((s32 *) D_00108314)))->v;
      v14 = ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) v8)->v - ((struct 
      {
        u8 pad[0x24];
        f32 v;
      } *) (*((s32 *) D_00108314)))->v;
      v18 = ((struct 
      {
        u8 pad[0x10];
        f32 v;
      } *) v8)->v - ((struct 
      {
        u8 pad[0x28];
        f32 v;
      } *) (*((s32 *) D_00108314)))->v;
      (*((s32 (**)(s32)) D_00100AA4))((u8 *) (&v10));
      v4C = ((struct 
      {
        u8 pad[0x2c];
        f32 v;
      } *) v20)->v / ((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) v8)->v;
      (*((s32 (**)(s32)) D_001004E8))(3);
      (*((s32 (**)(s32, s32)) D_001004FC))(1, 0);
      (*((s32 (**)(s32, s32)) D_001004FC))(2, 1);
      (*((s32 (**)(s32, s32)) D_001004FC))(3, 1);
      (*((s32 (**)(s32, f32, f32, f32)) D_001004F4))(2, ((struct 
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
      (*((s32 (**)(s32, f32, f32, f32)) D_001004F4))(3, ((struct 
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
      (*((s32 (**)(s32, f32, f32, f32)) D_001004EC))(2, v4C, v4C, v4C);
      (*((s32 (**)(s32, f32, f32, f32)) D_001004EC))(3, v4C, v4C, v4C);
      (*((s32 (**)(s32, f32, f32)) D_001004F8))(2, 8192.0f, 8192.0f);
      (*((s32 (**)(s32, f32, f32)) D_001004F8))(3, 8192.0f, 8192.0f);
      (*((s32 (**)(f32, f32, f32)) D_001004E4))(0.5f, 0.5f, 0.5f);
      (*((s32 (**)(void)) D_001004F0))();
      (*((s32 (**)(s32)) D_00100A14))(((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a1)->v);
      (*((s32 (**)(s32)) D_00100490))(v8);
      (*((s32 (**)(s32)) D_00100A14))(((struct 
      {
        u8 pad[0x14];
        s32 v;
      } *) a1)->v);
      (*((s32 (**)(s32)) D_00100490))(vC);
      v40 = v40 + v48;
      v44 = v44 - 2e+02f;
    }

  }
}

