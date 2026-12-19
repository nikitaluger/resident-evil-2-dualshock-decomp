/* identical to func_80095864 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 D_800C3934;

s32 func_8009581C(s32 arg0, s16 arg1, s32 arg2) {
    s16 var_a3;
    s32 temp_t0;
    void *temp_v1;

    temp_t0 = arg0 & 0xFFFF;
    var_a3 = 0x48;
    if (temp_t0 >= 3) {
        return 0;
    }
    temp_v1 = (temp_t0 * 0x10) + D_800C3934;
    (*(volatile s16 *)((s8 *)temp_v1 + 4)) = 0;
    (*(volatile s16 *)((s8 *)temp_v1 + 8)) = arg1;
    if ((u32) temp_t0 < 2U) {
        if (arg2 & 0x10) {
            var_a3 = 0x49;
        }
        if (!(arg2 & 1)) {
            var_a3 |= 0x100;
        }
    } else {
        if (temp_t0 == 2) {
            if (!(arg2 & 1)) {
                var_a3 = 0x248;
            }
        }
    }
    if ((arg2 & 0x1000) != 0) {
        var_a3 |= 0x10;
    }
    (*(s16 *)((s8 *)((temp_t0 * 0x10) + D_800C3934) + 4)) = var_a3;
    return 1;
}
