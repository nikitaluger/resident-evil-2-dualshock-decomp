/* identical to func_8008831C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s8 *D_800AD070;
extern u8 *D_800AD074;
extern u8 *D_800AD078;
extern u8 *D_800AD07C;

s32 func_800882D4(void *arg0) {
    *D_800AD070 = 2;
    *D_800AD078 = M2C_FIELD(arg0, u8 *, 0);
    *D_800AD07C = M2C_FIELD(arg0, u8 *, 1);
    *D_800AD070 = 3;
    *D_800AD074 = M2C_FIELD(arg0, u8 *, 2);
    *D_800AD078 = M2C_FIELD(arg0, u8 *, 3);
    *D_800AD07C = 0x20;
    return 0;
}
