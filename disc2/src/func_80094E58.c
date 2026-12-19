/* identical to func_80094EA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
unsigned int func_8009884C();
extern s32 D_80012834;
extern s32 D_8001285C;
extern s32 D_80012894;
extern s32 *D_800B28EC;
extern u32 *D_800B28F4;
extern s32 *D_800B28F8;
extern u32 *D_800B2900;
extern u32 *D_800B2920;
s32 func_80094E58(u32 arg0)
{
  u32 temp_s0;
  u32 t1;
  u32 t2;
  s32 ret;
  func_8009884C(&D_80012894, arg0);
  temp_s0 = *((volatile u32 *) D_800B2920);
  t1 = *((volatile u32 *) D_800B28F4);
  t2 = *((volatile u32 *) D_800B2900);
  func_8009884C(&D_80012834, (t1 >> 0x18) & 1, (t2 >> 0x18) & 1, *D_800B28EC, *D_800B28F8);
  func_8009884C(&D_8001285C, ((u32) (~temp_s0)) >> 0x1F, (temp_s0 >> 0x1E) & 1, (temp_s0 >> 0x1D) & 1, (temp_s0 >> 0x1C) & 1, (temp_s0 >> 0x1B) & 1, (temp_s0 >> 0x19) & 1, (temp_s0 >> 0x17) & 1);
  *D_800B2920 = 0x80000000;
  *D_800B28F4 = 0;
  *D_800B2900 = 0;
  ret = 0;
  *((volatile u32 *) D_800B2900);
  *D_800B2920 = 0x60000000;
  return ret;
}

