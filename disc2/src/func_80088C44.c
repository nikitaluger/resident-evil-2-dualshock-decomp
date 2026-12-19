/* identical to func_80088C8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 D_800EA1EC;
extern s32 D_800EAD54;
extern s32 D_800EAE54;

s32 func_80088C44(s32 arg0) {
    u8 __repair_frame[8];
    s32 temp_a1;
    s32 temp_v0;
    s32 var_a0;
    u16 temp_v1_2;
    void *temp_v1;

    temp_a1 = ((arg0 - (D_800EAD54 + (D_800EAE54 << 5))) >> 2) / 504;
    temp_v1 = D_800EAD54 + (temp_a1 << 5);
    temp_v1_2 = M2C_FIELD(temp_v1, u16 *, 6);
    if (M2C_FIELD(temp_v1, s16 *, 0) != 4) {
        return 1;
    }
    var_a0 = 0;
    if ((s16) temp_v1_2 > 0) {
        do {
            temp_v0 = var_a0 + temp_a1;
            var_a0 += 1;
            *(s16 *)(D_800EAD54 + (temp_v0 << 5)) = 0;
        } while (var_a0 < (s16) temp_v1_2);
    }
    D_800EA1EC = var_a0 + temp_a1;
    return 0;
}
