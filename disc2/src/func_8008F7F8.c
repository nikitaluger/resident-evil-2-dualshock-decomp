/* identical to func_8008F840 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK gSpriteEnvFmtTpage;
extern M2C_UNK (*g_printf)(M2C_UNK *, s32, s32, s32, s32);

void func_8008F7F8(s32 arg0) {
    u32 temp_a3;

    temp_a3 = arg0 & 0xFFFF;
    g_printf(&gSpriteEnvFmtTpage, (temp_a3 >> 7) & 3, (temp_a3 >> 5) & 3, (temp_a3 << 6) & 0x7C0, ((temp_a3 * 0x10) & 0x100) + ((temp_a3 >> 2) & 0x200));
}
