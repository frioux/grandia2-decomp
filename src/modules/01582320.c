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
typedef struct 
{
  s32 w[3];
} Block12;
extern u8 D_00100588[];
extern u8 D_00100594[];
extern u8 D_00100618[];
extern u8 D_00100980[];
extern f32 func_015843E0(s32, s32);
void func_01582320(s32 a0, s32 a1, s32 a2)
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
  s32 v40;
  s32 pad44;
  s32 pad48;
  f32 v4C;
  f32 v50;
  s32 v54;
  s32 v58;
  s32 v5C;
  f32 v60;
  f32 v64;
  f32 v68;
  f32 v6C;
  s32 pad70;
  s32 pad74;
  s32 pad78;
  s32 pad7C;
  (*((s32 (**)(s32)) D_00100594))(16);
  (*((s32 (**)(s32, s32)) D_00100588))(0, 8);
  (*((s32 (**)(s32, s32)) D_00100588))(1, 10);
  v20 = (v22 = (s16) ((struct 
  {
    u8 pad[0x94];
    f32 v;
  } *) a2)->v);
  v24 = (v26 = v20 >> 1);
  v2A = 0;
  v28 = 0;
  v2E = 255;
  v2C = 255;
  v30 = 0;
  v32 = 0;
  v58 = a1 + 0x10c;
  v5C = (u8 *) (&v20);
  v4C = (v50 = 1.0f);
  v54 = 0;
  vC = a1 + 0x404;
  v10 = a1 + 0x484;
  while (((u32) vC) < v10)
  {
    v60 = func_015843E0(a2, vC) * 0.5f;
    if (0.0f < v60)
    {
      v64 = (v68 = (v6C = v60));
      (*((s32 (**)(s32)) D_00100980))((u8 *) (&v60));
      *((Block12 *) ((u8 *) (&v40))) = ((struct 
      {
        u8 pad[4];
        Block12 v;
      } *) vC)->v;
      (*((s32 (**)(s32, s32, s32)) D_00100618))((u8 *) (&v40), 0, 50);
    }
    vC = vC + 16;
  }

}

