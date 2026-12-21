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

/* Swaps two u16 fields at offsets 0x18 and 0x24 in each GT4 primitive
 * (0x34-byte stride), for a count*2 primitive list. Used to fix UV/vertex
 * ordering on parts model primitives. */
void swapGt4UvPairs(void *arg0, u8 *arg1) {
    u32 n;
    u32 cnt;
    u32 old;
    u16 tmp;
    u8 *gt4;

    n = *(s32 *)(arg0 + 0x14) * 2;
    cnt = n - 1;
    if ((n & 0xFFFE) != 0) {
        gt4 = arg1;
        do {
            old = cnt;
            cnt += 0xFFFF;
            tmp = *(u16 *)(gt4 + 0x18);
            *(u16 *)(gt4 + 0x18) = *(u16 *)(gt4 + 0x24);
            *(u16 *)(gt4 + 0x24) = tmp;
            gt4 += 0x34;
        } while ((u16) old != 0);
    }
}
