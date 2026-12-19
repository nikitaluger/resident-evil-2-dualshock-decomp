/* identical to func_800428CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8008E1AC(void *, void *, s32);         /* extern */
extern M2C_UNK D_800A6E64;

void func_800428A4(void *arg0) {
    s32 temp_a2;
    u16 temp_v0;
    void *var_a1;

    if ((u32) ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) - 9) < 3U) {
        temp_a2 = M2C_FIELD(arg0, s32 *, 0x198);
        var_a1 = temp_a2 + 0xD70;
        if (M2C_FIELD(arg0, u8 *, 8) == 0xE) {
            var_a1 = temp_a2 + 0xB6C;
        }
        if (M2C_FIELD(var_a1, s16 *, 0x86) != 0xFF) {
            temp_v0 = *((M2C_UNK *)((s8 *)&D_800A6E64 + (M2C_FIELD(var_a1, s8 *, 0x7A) * 2)));
            M2C_FIELD(var_a1, u16 *, 0x6C) = temp_v0;
            if ((temp_v0 & 0xFFFF) == 0x8000) {
                M2C_FIELD(var_a1, u16 *, 0x6C) = 0U;
                M2C_FIELD(var_a1, s16 *, 0x86) = 0xFF;
                return;
            }
            M2C_FIELD(var_a1, s8 *, 0x7A) = (s8) ((u8) M2C_FIELD(var_a1, s8 *, 0x7A) + 1);
            func_8008E1AC(var_a1 + 0x68, var_a1 + 0x18, temp_a2);
        }
    }
}
