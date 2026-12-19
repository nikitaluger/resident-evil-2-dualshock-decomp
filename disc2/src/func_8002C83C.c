/* identical to func_8002C820 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

u32 func_8002C83C(s8 *p, s8 *cp) {
    s32 x;
    s32 y;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;

    e = M2C_FIELD(cp, s16 *, 4);
    f = M2C_FIELD(cp, s16 *, 6);
    x = M2C_FIELD(p, s32 *, 0) - e;
    y = M2C_FIELD(p, s32 *, 8) - f;
    a = M2C_FIELD(cp, s16 *, 8) - e;
    b = M2C_FIELD(cp, s16 *, 0xA) - f;
    c = M2C_FIELD(cp, s16 *, 0x10) - e;
    d = M2C_FIELD(cp, s16 *, 0x12) - f;
    if (a * y > b * x || c * y < d * x) {
        return 0;
    }
    x -= M2C_FIELD(cp, s16 *, 0xC) - e;
    y -= M2C_FIELD(cp, s16 *, 0xE) - f;
    a -= M2C_FIELD(cp, s16 *, 0xC) - e;
    b -= M2C_FIELD(cp, s16 *, 0xE) - f;
    c -= M2C_FIELD(cp, s16 *, 0xC) - e;
    d -= M2C_FIELD(cp, s16 *, 0xE) - f;
    if (a * y < b * x || c * y > d * x) {
        return 0;
    }
    return 1;
}
