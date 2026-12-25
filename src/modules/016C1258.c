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
extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_0010190C[];
extern u8 D_00101970[];
extern u8 D_00108064[];
extern u8 D_001082F8[];
void func_016C1258(s32 a0, s32 a1, s32 a2)
{
  s32 vC;
  s32 v10;
  s32 v14;
  s32 v18;
  s32 v1C;
  s32 v20;
  f32 v24;
  ((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v++;
  ((struct 
  {
    u8 pad[0x18];
    s32 v;
  } *) a1)->v = (((struct 
  {
    u8 pad[0x18];
    s32 v;
  } *) a1)->v + 0x666) & 0xffff;
  ((struct 
  {
    u8 pad[0x1c];
    s32 v;
  } *) a1)->v = (((struct 
  {
    u8 pad[0x1c];
    s32 v;
  } *) a1)->v + 0x444) & 0xffff;
  if (((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v < 41)
  {
    ((struct 
    {
      u8 pad[0x20];
      f32 v;
    } *) a1)->v = (((struct 
    {
      u8 pad[0x24];
      f32 v;
    } *) a1)->v = (*((f32 (**)(s32)) D_00100A44))((((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) a1)->v * 0x4000) / 40));
  }
  else
    if (((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v < 71)
  {
    ((struct 
    {
      u8 pad[0x20];
      f32 v;
    } *) a1)->v = (((struct 
    {
      u8 pad[0x24];
      f32 v;
    } *) a1)->v = 1.0f);
  }
  else
    if (((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v < 89)
  {
    ((struct 
    {
      u8 pad[0x20];
      f32 v;
    } *) a1)->v = (*((f32 (**)(s32)) D_00100A44))((((((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) a1)->v - 70) * 0x4000) / 50) + 0xc000) + 2.0f;
    ((struct 
    {
      u8 pad[0x24];
      f32 v;
    } *) a1)->v = 1.0f;
  }
  else
    if (((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v < 121)
  {
    ((struct 
    {
      u8 pad[0x20];
      f32 v;
    } *) a1)->v = (*((f32 (**)(s32)) D_00100A44))((((((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) a1)->v - 70) * 0x4000) / 50) + 0xc000) + 2.0f;
    ((struct 
    {
      u8 pad[0x24];
      f32 v;
    } *) a1)->v = (*((f32 (**)(s32)) D_00100A44))(((((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) a1)->v - 88) * 0x200) + 0x4000);
  }
  else
  {
    ((struct 
    {
      u8 pad[0x20];
      f32 v;
    } *) a1)->v = (((struct 
    {
      u8 pad[0x24];
      f32 v;
    } *) a1)->v = 0.0f);
  }
  if (((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v < 51)
  {
    ((struct 
    {
      u8 pad[0x28];
      f32 v;
    } *) a1)->v = ((*((f32 (**)(s32)) D_00100598))((((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) a1)->v * 0x8000) / 50) * (-0.5f)) + 0.5f;
  }
  else
    if (((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v < 89)
  {
    ((struct 
    {
      u8 pad[0x28];
      f32 v;
    } *) a1)->v = 1.0f;
  }
  else
    if (((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v < 161)
  {
    ((struct 
    {
      u8 pad[0x28];
      f32 v;
    } *) a1)->v = ((*((f32 (**)(s32)) D_00100598))(((((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) a1)->v - 88) * 0x8000) / 72) * 0.5f) + 0.5f;
  }
  else
  {
    ((struct 
    {
      u8 pad[0x28];
      s32 v;
    } *) a1)->v = 0;
  }
  if (((struct 
  {
    u8 pad[0x4];
    s32 v;
  } *) a1)->v >= 16)
  {
    vC = 64;
    v10 = 0;
    v14 = a1 + 140;
    v18 = a1 + 0xc8c;
    while (((u32) v14) < v18)
    {
      switch (*((s32 *) v14))
      {
        case 0:
          if (!(a2 || (v10 > 0)))
        {
          (*((s32 *) v14))++;
          ((struct 
          {
            u8 pad[0x4];
            f32 v;
          } *) v14)->v = ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 0.5f) + 0.75f;
          ((struct 
          {
            u8 pad[0x8];
            s32 v;
          } *) v14)->v = 0;
          ((struct 
          {
            u8 pad[0xc];
            f32 v;
          } *) v14)->v = ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 0.6f) + 0.7f;
          ((struct 
          {
            u8 pad[0x10];
            f32 v;
          } *) v14)->v = 1.0f / (((struct 
          {
            u8 pad[0xc];
            f32 v;
          } *) v14)->v * 2e+01f);
          ((struct 
          {
            u8 pad[0x14];
            f32 v;
          } *) v14)->v = 0.5f;
          v1C = (s32) ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 65536.0f);
          v24 = (((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 4e+01f;
          ((struct 
          {
            u8 pad[0x18];
            f32 v;
          } *) v14)->v = (((struct 
          {
            u8 pad[0xc];
            f32 v;
          } *) a1)->v + ((*((f32 (**)(s32)) D_00100598))(((struct 
          {
            u8 pad[0x18];
            s32 v;
          } *) a1)->v) * 8e+01f)) + ((*((f32 (**)(s32)) D_00100598))(v1C) * v24);
          ((struct 
          {
            u8 pad[0x1c];
            f32 v;
          } *) v14)->v = (((struct 
          {
            u8 pad[0x4];
            f32 v;
          } *) v14)->v * 5e+01f) * 0.5f;
          ((struct 
          {
            u8 pad[0x20];
            f32 v;
          } *) v14)->v = (((struct 
          {
            u8 pad[0x14];
            f32 v;
          } *) a1)->v + ((*((f32 (**)(s32)) D_00100A44))(((struct 
          {
            u8 pad[0x18];
            s32 v;
          } *) a1)->v) * 8e+01f)) + ((*((f32 (**)(s32)) D_00100A44))(v1C) * v24);
          if ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) <= 0.5f)
          {
            v1C = (s32) ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 65536.0f);
            v20 = ((s32) ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 1.82e+03f)) + 0x38e3;
            v24 = ((((f32) (*((s32 (**)(void)) D_00101970))()) / 32768.0f) * 0.8f) + 3.6f;
            ((struct 
            {
              u8 pad[0x24];
              f32 v;
            } *) v14)->v = ((*((f32 (**)(s32)) D_00100598))(v20) * v24) * (*((f32 (**)(s32)) D_00100598))(v1C);
            ((struct 
            {
              u8 pad[0x28];
              f32 v;
            } *) v14)->v = v24 * (*((f32 (**)(s32)) D_00100A44))(v20);
            ((struct 
            {
              u8 pad[0x2c];
              f32 v;
            } *) v14)->v = ((*((f32 (**)(s32)) D_00100598))(v20) * v24) * (*((f32 (**)(s32)) D_00100A44))(v1C);
          }
          else
          {
            *((s32 *) (v14 + 36)) = 0;
            ((struct 
            {
              u8 pad[0x4];
              s32 v;
            } *) (v14 + 36))->v = 0;
            ((struct 
            {
              u8 pad[0x8];
              s32 v;
            } *) (v14 + 36))->v = 0;
          }
          v10 = v10 + 1;
        }
        else
        {
          vC = vC - 1;
        }
          break;

        case 1:
          ((struct 
        {
          u8 pad[0x8];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x8];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x10];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x18];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x18];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x24];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x1c];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x1c];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x28];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x2c];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x14];
          f32 v;
        } *) v14)->v = (((struct 
        {
          u8 pad[0x8];
          f32 v;
        } *) v14)->v * 0.5f) + 0.5f;
          if (1.0f <= ((struct 
        {
          u8 pad[0x8];
          f32 v;
        } *) v14)->v)
        {
          (*((s32 *) v14))++;
          ((struct 
          {
            u8 pad[0x8];
            s32 v;
          } *) v14)->v = 0;
          ((struct 
          {
            u8 pad[0x10];
            f32 v;
          } *) v14)->v = 1.0f / (((struct 
          {
            u8 pad[0xc];
            f32 v;
          } *) v14)->v * 3e+01f);
        }
          break;

        case 2:
          ((struct 
        {
          u8 pad[0x8];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x8];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x10];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x18];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x18];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x24];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x1c];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x1c];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x28];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x2c];
          f32 v;
        } *) v14)->v;
          if (1.0f <= ((struct 
        {
          u8 pad[0x8];
          f32 v;
        } *) v14)->v)
        {
          (*((s32 *) v14))++;
          ((struct 
          {
            u8 pad[0x14];
            f32 v;
          } *) v14)->v = 1.0f;
          ((struct 
          {
            u8 pad[0x10];
            f32 v;
          } *) v14)->v = 1.0f / (((struct 
          {
            u8 pad[0xc];
            f32 v;
          } *) v14)->v * 2e+01f);
        }
          break;

        case 3:
          ((struct 
        {
          u8 pad[0x14];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x14];
          f32 v;
        } *) v14)->v - ((struct 
        {
          u8 pad[0x10];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x18];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x18];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x24];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x1c];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x1c];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x28];
          f32 v;
        } *) v14)->v;
          ((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v14)->v = ((struct 
        {
          u8 pad[0x20];
          f32 v;
        } *) v14)->v + ((struct 
        {
          u8 pad[0x2c];
          f32 v;
        } *) v14)->v;
          if (((struct 
        {
          u8 pad[0x14];
          f32 v;
        } *) v14)->v <= 0.0f)
        {
          *((s32 *) v14) = 0;
        }
          break;

      }

      v14 = v14 + 48;
    }

    if (((struct 
    {
      u8 pad[0x4];
      s32 v;
    } *) a1)->v == 88)
    {
      v20 = a0 + 128;
      v1C = ((s32) ((u8 *) (&((struct 
      {
        u8 b[0x254];
      } *) (*((s32 *) D_001082F8)))[((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a1)->v]))) + 128;
      (*((s32 (**)(s32, s32, s32)) D_00108064))(a0, (s32) ((u8 *) (&((struct 
      {
        u8 b[0x254];
      } *) (*((s32 *) D_001082F8)))[((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a1)->v])), (s32) ((((double) (*((f32 (**)(f32, f32)) D_0010190C))((*((f32 *) v20)) - (*((f32 *) v1C)), ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) v20)->v - ((struct 
      {
        u8 pad[0x8];
        f32 v;
      } *) v1C)->v)) * 65536.0) / 6.283184));
      *((s32 *) a1) = 3;
    }
    else
      if (!vC)
    {
      *((s32 *) a1) = 0;
    }
  }
}

