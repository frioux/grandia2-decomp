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
extern u8 D_00100730[];
extern u8 D_00100AA4[];
extern u8 D_0010190C[];
extern u8 D_00108064[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
void func_01241460(s32 a0, s32 a1, s32 a2, s32 a3)
{
  s32 v10;
  s32 v14;
  s32 pad18;
  s32 pad1C;
  f32 v20;
  f32 v24;
  f32 v28;
  s32 pad2C;
  f32 v30;
  f32 v34;
  f32 v38;
  s32 pad3C;
  s32 v40;
  v20 = ((struct 
  {
    u8 pad[0x14];
    f32 v;
  } *) a1)->v + (((struct 
  {
    u8 pad[0x20];
    f32 v;
  } *) a1)->v * ((struct 
  {
    u8 pad[0x34];
    f32 v;
  } *) a1)->v);
  v24 = ((struct 
  {
    u8 pad[0x18];
    f32 v;
  } *) a1)->v + (((struct 
  {
    u8 pad[0x24];
    f32 v;
  } *) a1)->v * ((struct 
  {
    u8 pad[0x34];
    f32 v;
  } *) a1)->v);
  v28 = ((struct 
  {
    u8 pad[0x1c];
    f32 v;
  } *) a1)->v + (((struct 
  {
    u8 pad[0x28];
    f32 v;
  } *) a1)->v * ((struct 
  {
    u8 pad[0x34];
    f32 v;
  } *) a1)->v);
  v10 = a2;
  v14 = (s32) ((u8 *) (&((struct 
  {
    u8 b[8];
  } *) a2)[a3]));
  v40 = *((s32 *) D_001082F8);
  while (((u32) v10) < v14)
  {
    switch (*((s32 *) v10))
    {
      case 0:
        if ((*((u32 *) (*((s32 *) D_00108338)))) & (1 << (*((s32 *) v40))))
      {
        (*((s32 *) v10))++;
      }
        break;

      case 1:
        v30 = ((struct 
      {
        u8 pad[0x80];
        f32 v;
      } *) v40)->v - v20;
        v34 = ((struct 
      {
        u8 pad[0x84];
        f32 v;
      } *) v40)->v - v24;
        v38 = ((struct 
      {
        u8 pad[0x88];
        f32 v;
      } *) v40)->v - v28;
        (*((s32 (**)(s32)) D_00100AA4))((u8 *) (&v30));
        if ((*((f32 (**)(s32, s32)) D_00100730))((u8 *) (&v30), a1 + 32) <= 0.0f)
      {
        ((struct 
        {
          u8 pad[0x4];
          s32 v;
        } *) v10)->v = 20;
        (*((s32 *) v10))++;
      }
        break;

      case 2:
        if (!((struct 
      {
        u8 pad[0x4];
        s32 v;
      } *) v10)->v)
      {
        (*((s32 (**)(s32, s32, s32)) D_00108064))(a0, v40, (s32) ((((double) (*((f32 (**)(f32, f32)) D_0010190C))(((struct 
        {
          u8 pad[0x80];
          f32 v;
        } *) a0)->v - ((struct 
        {
          u8 pad[0x80];
          f32 v;
        } *) v40)->v, ((struct 
        {
          u8 pad[0x88];
          f32 v;
        } *) a0)->v - ((struct 
        {
          u8 pad[0x88];
          f32 v;
        } *) v40)->v)) * 65536.0) / 6.283184));
        (*((s32 *) v10))++;
      }
      else
      {
        ((struct 
        {
          u8 pad[0x4];
          s32 v;
        } *) v10)->v--;
      }
        break;

    }

    v10 = v10 + 8;
    v40 = v40 + 0x254;
  }

}

