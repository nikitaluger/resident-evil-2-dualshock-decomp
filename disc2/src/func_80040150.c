/* identical to func_80040134 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8001700C(void *, M2C_UNK);             /* extern */

void func_80040150(void *arg0) {
    u16 temp_v1_2;
    s32 temp_v1;
    void *temp_s1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 5);
    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 0x16C);
    if (temp_v1 != 1) {
        if ((temp_v1 < 2) && (temp_v1 == 0)) {
            M2C_FIELD(arg0, u8 *, 5) = 1U;
            func_8001700C(temp_s1, 0xBFBF10);
            M2C_FIELD(arg0, u16 *, 0x158) = 0x3CU;
            goto block_4;
        }
    } else {
block_4:
        M2C_FIELD(temp_s1, u16 *, 4) = (u16) (M2C_FIELD(temp_s1, u16 *, 4) + 8);
        M2C_FIELD(temp_s1, u16 *, 6) = (u16) (M2C_FIELD(temp_s1, u16 *, 6) + 8);
        temp_v1_2 = M2C_FIELD(arg0, u16 *, 0x158);
        M2C_FIELD(arg0, u16 *, 0x158) = (u16) (temp_v1_2 - 1);
        if (temp_v1_2 == 0) {
            M2C_FIELD(arg0, u8 *, 5) = 2U;
        }
    }
}



