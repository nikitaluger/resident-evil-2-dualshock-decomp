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

s32 scaGetFloorLowY(void *);
s32 SquareRoot0(s32);
int abs(int);

s32 func_8004F6F8(void *pEm, s32 R, void *pT_xz) {
    u32 r;
    s32 r2;
    s32 z;
    s32 y;
    s32 Z;

    (void) R;
    r = M2C_FIELD(pT_xz, u16 *, 6) >> 1;
    Z = abs((M2C_FIELD(pT_xz, s16 *, 2) + r) - M2C_FIELD(pEm, s32 *, 0x8C));
    if ((s32) (r >> 1) < Z) {
        r2 = (s32) (((Z * 2) - r) * 0xA0) / (s32) r;
        M2C_FIELD(pEm, s32 *, 0x3C) += r2;
    }
    z = (M2C_FIELD(pEm, s32 *, 0x8C) + M2C_FIELD(pEm, s16 *, 0xA2)) - (M2C_FIELD(pT_xz, s16 *, 2) + r);
    y = M2C_FIELD(pEm, s32 *, 0x3C) - (scaGetFloorLowY(pT_xz) - r);
    Z = SquareRoot0(z * z + y * y);
    r -= Z;
    if (abs((s32) r) > 10) {
        Z++;
        z = z * (s32) r / Z;
        y = y * (s32) r / Z;
        M2C_FIELD(pEm, s32 *, 0x8C) += z;
        M2C_FIELD(pEm, s32 *, 0x3C) += y;
    }
    return 1;
}
