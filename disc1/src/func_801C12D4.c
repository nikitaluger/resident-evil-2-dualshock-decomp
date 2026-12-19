/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK jointsTrans(void *, s32, M2C_UNK *);      /* extern */
M2C_UNK CompM(s32, s32, s32);               /* extern */
M2C_UNK RotMatrix(s32, s32);                    /* extern */
M2C_UNK func_801C11CC(void *);                      /* extern */
extern M2C_UNK gAidaJhHead01;
extern M2C_UNK gAidaJhHead12;
extern M2C_UNK gAidaJhHead15;
extern M2C_UNK gAidaJhHead09;
extern M2C_UNK gAidaJhHead0C;

void func_801C12D4(void *arg0) {
    volatile u64 scratch[4];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s3;

    temp_s1 = arg0 + 0x24;
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x198);
    RotMatrix(arg0 + 0x74, temp_s1);
    temp_s3 = temp_s0 + 0x48;
    CompM(temp_s1, temp_s0 + 0x18, temp_s3);
    temp_s1_2 = temp_s0 + 0xF4;
    CompM(temp_s3, temp_s0 + 0xC4, temp_s1_2);
    CompM(temp_s1_2, temp_s0 + 0x170, temp_s0 + 0x1A0);
    CompM(temp_s1_2, temp_s0 + 0x374, temp_s0 + 0x3A4);
    CompM(temp_s3, temp_s0 + 0x624, temp_s0 + 0x654);
    CompM(temp_s3, temp_s0 + 0x828, temp_s0 + 0x858);
    jointsTrans(arg0, temp_s0, &gAidaJhHead01);
    jointsTrans(arg0, temp_s0, &gAidaJhHead12);
    jointsTrans(arg0, temp_s0, &gAidaJhHead15);
    jointsTrans(arg0, temp_s0, &gAidaJhHead09);
    jointsTrans(arg0, temp_s0, &gAidaJhHead0C);
    func_801C11CC(arg0);
}
