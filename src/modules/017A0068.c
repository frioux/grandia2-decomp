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
extern u8 D_001015B8[];
extern u8 D_001015BC[];
extern u8 D_001015C0[];
extern u8 D_001015C8[];
extern u8 D_001015CC[];
extern u8 D_001015D0[];
extern u8 D_001015E0[];
extern u8 D_001015F4[];
extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_001080C8[];
extern u8 D_001080CC[];
extern u8 D_001080D0[];
extern u8 D_001080F8[];
extern u8 D_00108100[];
extern u8 D_00108120[];
extern u8 D_00108124[];
extern u8 D_00108128[];
extern u8 D_001082F8[];
extern u8 D_00108318[];
extern u8 D_017A0B80[];
extern s32 func_017A09C0();
extern s32 func_017A0A98();
void func_017A0068(s32 a0)
{
  s32 v4;
  s32 v8;
  s32 vC;
  s32 v10;
  f32 v14;
  v4 = ((struct 
  {
    u8 pad[0x14];
    s32 v;
  } *) a0)->v;
  v8 = ((struct 
  {
    u8 pad[0x18];
    s32 v;
  } *) a0)->v;
  switch (((struct 
  {
    u8 pad[0x8];
    s32 v;
  } *) a0)->v)
  {
    case 0:
      (*((s32 (**)(s32, s32, s32, s32)) D_0010805C))(0, 120, v8, func_017A09C0);
      (*((s32 (**)(s32, s32)) D_001080F8))(*((s32 *) v8), 5);
      ((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v = 0;
      ((struct 
    {
      u8 pad[0x8];
      s32 v;
    } *) a0)->v++;

    case 1:
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v < 33)
    {
      vC = *((s32 *) D_001082F8);
      v14 = 1.0f - (((f32) ((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a0)->v) / 32.0f);
      v10 = 0;
      while (v10 < 12)
      {
        ((struct 
        {
          u8 pad[0xc];
          f32 v;
        } *) vC)->v = v14;
        v10 = v10 + 1;
        vC = vC + 0x254;
      }

      ((struct 
      {
        u8 pad[0xc];
        f32 v;
      } *) v8)->v = 1.0f;
    }
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v == 120)
    {
      (*((s32 (**)(void)) D_00108120))();
    }
    else
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v == 128)
    {
      (*((s32 (**)(s32, s32)) D_00108128))(D_017A0B80, 2);
    }
    else
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v == 160)
    {
      ((s32 (*)(s32, s32)) ((struct 
      {
        u8 pad[0x28];
        s32 v;
      } *) (*((s32 *) (*((s32 *) (*((s32 *) D_00108318)))))))->v)(*((s32 *) (*((s32 *) D_00108318))), 0);
      (*((s32 (**)(s32, s32)) D_001015B8))(*((s32 *) (*((s32 *) D_00108318))), 255);
      (*((s32 (**)(s32, s32)) D_001015BC))(*((s32 *) (*((s32 *) D_00108318))), 0);
      (*((s32 (**)(s32, f32, f32)) D_001015C8))(*((s32 *) (*((s32 *) D_00108318))), 0.0f, 0.0f);
      (*((s32 (**)(s32, f32, f32)) D_001015CC))(*((s32 *) (*((s32 *) D_00108318))), 6.4e+02f, 4.8e+02f);
      (*((s32 (**)(s32, f32)) D_001015D0))(*((s32 *) (*((s32 *) D_00108318))), 3.6e+02f);
      *((s32 *) v4) = 0;
      (*((s32 (**)(s32, s32, f32, f32, f32, f32)) D_001015E0))(*((s32 *) (*((s32 *) D_00108318))), 0, 0.0f, 1.0f, 1.0f, 1.0f);
      (*((s32 (**)(s32, s32, f32, f32, f32, f32)) D_001015E0))(*((s32 *) (*((s32 *) D_00108318))), 1, 0.0f, 1.0f, 1.0f, 1.0f);
      (*((s32 (**)(s32, s32, f32, f32, f32, f32)) D_001015E0))(*((s32 *) (*((s32 *) D_00108318))), 2, 0.0f, 1.0f, 1.0f, 1.0f);
      (*((s32 (**)(s32, s32, f32, f32, f32, f32)) D_001015E0))(*((s32 *) (*((s32 *) D_00108318))), 3, 0.0f, 1.0f, 1.0f, 1.0f);
      (*((s32 (**)(s32, s32)) D_001015F4))(*((s32 *) (*((s32 *) D_00108318))), 1);
      ((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a0)->v = 0;
      ((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a0)->v++;
    }
      break;

    case 2:
      if (((f32) ((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v) >= (156.0f - (((struct 
    {
      u8 pad[0x10];
      f32 v;
    } *) a0)->v * 2.0f)))
    {
      ((struct 
      {
        u8 pad[0x50];
        s32 v;
      } *) v8)->v++;
      ((struct 
      {
        u8 pad[0x54];
        s32 v;
      } *) v8)->v = 0;
      ((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a0)->v++;
    }

    case 3:
      *((f32 *) v4) = (*((f32 *) v4)) + 0.027777778f;
      if (1.0f < (*((f32 *) v4)))
    {
      *((f32 *) v4) = 1.0f;
    }
      (*((s32 (**)(f32, f32, f32, f32, f32)) D_001080C8))(1.0f, 1.0f, 0.5f, 0.5f, *((f32 *) v4));
      (*((s32 (**)(f32, f32, f32, f32)) D_001080CC))((*((f32 (**)(s32)) D_00100A44))(((struct 
    {
      u8 pad[0xa8];
      s32 v;
    } *) v8)->v), 1.0f, (*((f32 (**)(s32)) D_00100598))(((struct 
    {
      u8 pad[0xa8];
      s32 v;
    } *) v8)->v), *((f32 *) v4));
      (*((s32 (**)(f32, f32)) D_001080D0))(0.2f, *((f32 *) v4));
      (*((s32 (**)(s32, s32, f32, f32, f32, f32)) D_001015E0))(*((s32 *) (*((s32 *) D_00108318))), 0, *((f32 *) v4), 1.0f, 1.0f, 1.0f);
      (*((s32 (**)(s32, s32, f32, f32, f32, f32)) D_001015E0))(*((s32 *) (*((s32 *) D_00108318))), 1, *((f32 *) v4), 1.0f, 1.0f, 1.0f);
      (*((s32 (**)(s32, s32, f32, f32, f32, f32)) D_001015E0))(*((s32 *) (*((s32 *) D_00108318))), 2, *((f32 *) v4), 1.0f, 1.0f, 1.0f);
      (*((s32 (**)(s32, s32, f32, f32, f32, f32)) D_001015E0))(*((s32 *) (*((s32 *) D_00108318))), 3, *((f32 *) v4), 1.0f, 1.0f, 1.0f);
      break;

    case 4:
      ((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v = 0;
      ((struct 
    {
      u8 pad[0x8];
      s32 v;
    } *) a0)->v++;

    case 5:
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v >= 9)
    {
      (*((s32 (**)(s32, s32)) D_001015C0))(*((s32 *) (*((s32 *) D_00108318))), 2);
      (*((s32 (**)(s32, f32)) D_001015D0))(*((s32 *) (*((s32 *) D_00108318))), 1.0f);
      (*((s32 (**)(s32, s32, s32, s32)) D_0010805C))(0, 0, v8, func_017A0A98);
      ((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a0)->v++;
      ((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a0)->v = 0;
    }
      break;

    case 6:
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v == 1)
    {
      (*((s32 (**)(f32, f32, f32, f32, f32)) D_001080C8))(1.0f, 1.0f, 0.5f, 0.5f, 0.0f);
      (*((s32 (**)(f32, f32, f32, f32)) D_001080CC))(1.0f, 0.0f, 0.0f, 0.0f);
      (*((s32 (**)(f32, f32)) D_001080D0))(0.2f, 0.0f);
      v10 = *((s32 *) D_001082F8);
      vC = 0;
      while (vC < 12)
      {
        ((struct 
        {
          u8 pad[0xc];
          f32 v;
        } *) v10)->v = 1.0f;
        vC = vC + 1;
        v10 = v10 + 0x254;
      }

    }
      if (!(*((s32 *) (*((s32 *) D_00108318)))))
    {
      (*((s32 (**)(void)) D_00108124))();
      ((struct 
      {
        u8 pad[0x50];
        s32 v;
      } *) v8)->v++;
      ((struct 
      {
        u8 pad[0x54];
        s32 v;
      } *) v8)->v = 0;
      (*((s32 (**)(s32, s32)) D_0010806C))(v8, 0);
      ((struct 
      {
        u8 pad[0xc];
        s32 v;
      } *) a0)->v = 0;
      ((struct 
      {
        u8 pad[0x8];
        s32 v;
      } *) a0)->v++;
    }
      break;

    case 7:
      if (((struct 
    {
      u8 pad[0xc];
      s32 v;
    } *) a0)->v >= 129)
    {
      (*((s32 (**)(s32)) D_00108100))(((struct 
      {
        u8 pad[0x14];
        s32 v;
      } *) a0)->v);
      *((s32 *) a0) = 0;
      ((struct 
      {
        u8 pad[0x50];
        s32 v;
      } *) v8)->v++;
      ((struct 
      {
        u8 pad[0x54];
        s32 v;
      } *) v8)->v = 0;
      (*((s32 (**)(s32, s32, s32, s32)) D_0010805C))(1, 64, 0, 0);
    }
      break;

  }

}

