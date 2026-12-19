unsigned int biosA0Printf();
extern s32 D_80012834;
extern s32 D_8001285C;
extern s32 D_80012894;
extern s32 *D_800B2930;
extern u32 *D_800B2938;
extern s32 *D_800B293C;
extern u32 *D_800B2944;
extern u32 *D_800B2964;
s32 func_80094EA0(u32 arg0)
{
  u32 temp_s0;
  u32 t1;
  u32 t2;
  s32 ret;
  biosA0Printf(&D_80012894, arg0);
  temp_s0 = *((volatile u32 *) D_800B2964);
  t1 = *((volatile u32 *) D_800B2938);
  t2 = *((volatile u32 *) D_800B2944);
  biosA0Printf(&D_80012834, (t1 >> 0x18) & 1, (t2 >> 0x18) & 1, *D_800B2930, *D_800B293C);
  biosA0Printf(&D_8001285C, ((u32) (~temp_s0)) >> 0x1F, (temp_s0 >> 0x1E) & 1, (temp_s0 >> 0x1D) & 1, (temp_s0 >> 0x1C) & 1, (temp_s0 >> 0x1B) & 1, (temp_s0 >> 0x19) & 1, (temp_s0 >> 0x17) & 1);
  *D_800B2964 = 0x80000000;
  *D_800B2938 = 0;
  *D_800B2944 = 0;
  ret = 0;
  *((volatile u32 *) D_800B2944);
  *D_800B2964 = 0x60000000;
  return ret;
}

