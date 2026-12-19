/* identical to func_8005655C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *D_800CE2DC;

s32 func_80056534(void *arg0) {
    void *temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg0, M2C_UNK **, 0x1C);
    temp_a1 = M2C_FIELD(D_800CE2DC, s32 *, 0x20) + ((M2C_FIELD(temp_a2, u8 *, 1) + 1) * 0x10);
    M2C_FIELD(temp_a1, u16 *, 8) = (u16) ((M2C_FIELD(temp_a1, u16 *, 8) & 0x7F) | (M2C_FIELD(temp_a2, u16 *, 2) & 0xFF80));
    M2C_FIELD(arg0, M2C_UNK **, 0x1C) = (void *) (temp_a2 + 4);
    return 1;
}
