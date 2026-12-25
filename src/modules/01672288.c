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
extern u8 D_00101970[];
extern u8 D_00108070[];
extern u8 D_00108140[];
extern u8 D_001082F8[];
extern s32 func_01672C28(s32, f32, f32, f32, s32);
void func_01672288(s32 a0)
{
  s32 v4;
  s32 v8;
  s32 vC;
  v8 = a0 + 0x3f8;
  v4 = 0;
  for (; v4 < 11; v4 = v4 + 1, v8 = v8 + 84)
  {
    if ((*((s32 *) v8)) <= 0)
      continue;
    switch (*((s32 *) v8))
    {
      case 1:
        ((struct 
      {
        u8 pad[0x1c];
        f32 v;
      } *) v8)->v = ((struct 
      {
        u8 pad[0x1c];
        f32 v;
      } *) v8)->v + 0.125f;
        if (1.0f <= ((struct 
      {
        u8 pad[0x1c];
        f32 v;
      } *) v8)->v)
      {
        (*((s32 (**)(s32, s32, f32, s32)) D_00108070))((s32) ((u8 *) (&((struct 
        {
          u8 b[0x254];
        } *) (*((s32 *) D_001082F8)))[((struct 
        {
          u8 pad[0x1c];
          s32 v;
        } *) a0)->v])), (((struct 
        {
          u8 pad[0x14];
          s32 v;
        } *) v8)->v + 0x8000) & 0xffff, 0.0f, 0x503);
        ((struct 
        {
          u8 pad[0x1c];
          f32 v;
        } *) v8)->v = 1.0f;
        (*((s32 *) v8))++;
      }
        break;

      case 2:
        if (((struct 
      {
        u8 pad[0x794];
        s32 v;
      } *) a0)->v >= 3)
      {
        vC = 0;
        while (vC < 8)
        {
          func_01672C28(a0, ((struct 
          {
            u8 pad[0x20];
            f32 v;
          } *) v8)->v, ((struct 
          {
            u8 pad[0x24];
            f32 v;
          } *) v8)->v, ((struct 
          {
            u8 pad[0x28];
            f32 v;
          } *) v8)->v, 1);
          vC = vC + 1;
        }

        (*((s32 *) v8))++;
      }
      else
      {
        break;
      }

      case 3:
        ((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) v8)->v = ((struct 
      {
        u8 pad[0x20];
        f32 v;
      } *) v8)->v + ((struct 
      {
        u8 pad[0x2c];
        f32 v;
      } *) v8)->v;
        ((struct 
      {
        u8 pad[0x24];
        f32 v;
      } *) v8)->v = ((struct 
      {
        u8 pad[0x24];
        f32 v;
      } *) v8)->v + ((struct 
      {
        u8 pad[0x30];
        f32 v;
      } *) v8)->v;
        ((struct 
      {
        u8 pad[0x28];
        f32 v;
      } *) v8)->v = ((struct 
      {
        u8 pad[0x28];
        f32 v;
      } *) v8)->v + ((struct 
      {
        u8 pad[0x34];
        f32 v;
      } *) v8)->v;
        ((struct 
      {
        u8 pad[0x30];
        f32 v;
      } *) v8)->v = ((struct 
      {
        u8 pad[0x30];
        f32 v;
      } *) v8)->v - 1.0f;
        if (((struct 
      {
        u8 pad[0x24];
        f32 v;
      } *) v8)->v < (((struct 
      {
        u8 pad[0x38];
        f32 v;
      } *) v8)->v * 3e+01f))
      {
        vC = 0;
        while (vC < 8)
        {
          func_01672C28(a0, ((struct 
          {
            u8 pad[0x20];
            f32 v;
          } *) v8)->v, ((struct 
          {
            u8 pad[0x24];
            f32 v;
          } *) v8)->v, ((struct 
          {
            u8 pad[0x28];
            f32 v;
          } *) v8)->v, 2);
          vC = vC + 1;
        }

        ((struct 
        {
          u8 pad[0x24];
          f32 v;
        } *) v8)->v = (((struct 
        {
          u8 pad[0x38];
          f32 v;
        } *) v8)->v * 6e+01f) - ((struct 
        {
          u8 pad[0x24];
          f32 v;
        } *) v8)->v;
        ((struct 
        {
          u8 pad[0x30];
          f32 v;
        } *) v8)->v = ((struct 
        {
          u8 pad[0x30];
          f32 v;
        } *) v8)->v * (-0.9f);
        if ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) < 0.5f)
        {
          (*((s32 (**)(s32, s32)) D_00108140))(0x616, v8 + 32);
        }
        else
        {
          (*((s32 (**)(s32, s32)) D_00108140))(0x617, v8 + 32);
        }
      }
      else
        if ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) < 0.15f)
      {
        func_01672C28(a0, ((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v8)->v + (((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) - 0.5f) * (((struct 
        {
          u8 pad[0x38];
          f32 v;
        } *) v8)->v * 3e+01f)), ((struct 
        {
          u8 pad[0x24];
          f32 v;
        } *) v8)->v + (((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) - 0.5f) * (((struct 
        {
          u8 pad[0x38];
          f32 v;
        } *) v8)->v * 3e+01f)), ((struct 
        {
          u8 pad[0x28];
          f32 v;
        } *) v8)->v + (((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) - 0.5f) * (((struct 
        {
          u8 pad[0x38];
          f32 v;
        } *) v8)->v * 3e+01f)), 0);
      }
        ((struct 
      {
        u8 pad[0x3c];
        s32 v;
      } *) v8)->v = ((struct 
      {
        u8 pad[0x3c];
        s32 v;
      } *) v8)->v + ((struct 
      {
        u8 pad[0x40];
        s32 v;
      } *) v8)->v;
        ((struct 
      {
        u8 pad[0x44];
        s32 v;
      } *) v8)->v = ((struct 
      {
        u8 pad[0x44];
        s32 v;
      } *) v8)->v + ((struct 
      {
        u8 pad[0x48];
        s32 v;
      } *) v8)->v;
        ((struct 
      {
        u8 pad[0x4c];
        s32 v;
      } *) v8)->v = ((struct 
      {
        u8 pad[0x4c];
        s32 v;
      } *) v8)->v + ((struct 
      {
        u8 pad[0x50];
        s32 v;
      } *) v8)->v;
        break;

    }

  }

}

