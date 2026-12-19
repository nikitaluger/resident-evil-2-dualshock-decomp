/* identical to func_800429C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8008E1AC(void *, void *);              /* extern */

void func_80042998(void *arg0) {
    s32 temp_a1;
    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *var_a0;
    void *var_s0;

    if ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) == 0x12) {
        temp_a1 = M2C_FIELD(arg0, s32 *, 0x198);
        temp_v1 = M2C_FIELD(arg0, u8 *, 8);
        var_s0 = temp_a1 + 0xAC0;
        if ((temp_v1 & 1) && (temp_v1 < 0xAU)) {
            var_s0 = temp_a1 + 0xD70;
        }
        if (M2C_FIELD(arg0, u8 *, 8) == 0xE) {
            var_s0 += 0xAC;
        }
        if (M2C_FIELD(var_s0, s8 *, 0x7A) == 0) {
            temp_v0 = M2C_FIELD(var_s0, u16 *, 0x86) - 8;
            M2C_FIELD(var_s0, u16 *, 0x86) = temp_v0;
            var_a0 = var_s0 + 0x68;
            if ((s32) ((u32) temp_v0 << 0x10) < 0) {
                M2C_FIELD(var_s0, u16 *, 0x86) = 0U;
            }
        } else {
            temp_v0_2 = M2C_FIELD(var_s0, u16 *, 0x86) + 0x20;
            M2C_FIELD(var_s0, u16 *, 0x86) = temp_v0_2;
            var_a0 = var_s0 + 0x68;
            if ((s16) temp_v0_2 >= 0x201) {
                M2C_FIELD(var_s0, u16 *, 0x86) = 0x200U;
            }
        }
        M2C_FIELD(var_s0, u16 *, 0x6A) = (u16) (M2C_FIELD(var_s0, u16 *, 0x6A) + M2C_FIELD(var_s0, u16 *, 0x86));
        func_8008E1AC(var_a0, var_s0 + 0x18);
        M2C_FIELD(var_s0, s8 *, 0x7A) = 0;
    }
}


