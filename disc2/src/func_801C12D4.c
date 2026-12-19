/* identical to func_801C12D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_800197F4(void *, s32, M2C_UNK *);      /* extern */
M2C_UNK func_8002CEB0(s32, s32, s32);               /* extern */
M2C_UNK func_8008E1AC(s32, s32);                    /* extern */
M2C_UNK func_801C11CC(void *);                      /* extern */
extern M2C_UNK D_8009A8A4;
extern M2C_UNK D_8009A938;
extern M2C_UNK D_8009A9CC;
extern M2C_UNK D_8009AA94;
extern M2C_UNK D_8009AB14;

void func_801C12D4(void *arg0) {
    volatile u64 scratch[4];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s3;

    temp_s1 = arg0 + 0x24;
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x198);
    func_8008E1AC(arg0 + 0x74, temp_s1);
    temp_s3 = temp_s0 + 0x48;
    func_8002CEB0(temp_s1, temp_s0 + 0x18, temp_s3);
    temp_s1_2 = temp_s0 + 0xF4;
    func_8002CEB0(temp_s3, temp_s0 + 0xC4, temp_s1_2);
    func_8002CEB0(temp_s1_2, temp_s0 + 0x170, temp_s0 + 0x1A0);
    func_8002CEB0(temp_s1_2, temp_s0 + 0x374, temp_s0 + 0x3A4);
    func_8002CEB0(temp_s3, temp_s0 + 0x624, temp_s0 + 0x654);
    func_8002CEB0(temp_s3, temp_s0 + 0x828, temp_s0 + 0x858);
    func_800197F4(arg0, temp_s0, &D_8009A8A4);
    func_800197F4(arg0, temp_s0, &D_8009A938);
    func_800197F4(arg0, temp_s0, &D_8009A9CC);
    func_800197F4(arg0, temp_s0, &D_8009AA94);
    func_800197F4(arg0, temp_s0, &D_8009AB14);
    func_801C11CC(arg0);
}
