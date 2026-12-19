/* identical to func_80069ADC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8006947C(u32, s32, M2C_UNK, M2C_UNK);  /* extern */
u32 func_80069668(M2C_UNK);                         /* extern */
M2C_UNK func_800698B4(M2C_UNK);                     /* extern */
M2C_UNK func_80069BB4(s32, s32);                    /* extern */

void func_80069ADC(s32 arg0, M2C_UNK arg1, s32 arg2) {
    s32 var_a0;
    s32 var_a1;
    u32 temp_s0;

    temp_s0 = func_80069668(0);
    if (arg0 != 0x13) {
        if ((u32) (arg0 - 0xE) < 6U) {
            func_800698B4(1);
            func_8006947C(0U, arg0, arg1, 1);
            func_80069BB4(0, arg2);
            func_8006947C(1U, arg0, arg1, 2);
            var_a0 = 1;
            var_a1 = arg2 + 0x4B0;
        } else {
            goto block_4;
        }
    } else {
block_4:
        func_8006947C(temp_s0, arg0, arg1, 0);
        var_a0 = temp_s0 >> 1;
        var_a0 += temp_s0;
        var_a1 = arg2;
    }
    func_80069BB4(var_a0, var_a1);
}


