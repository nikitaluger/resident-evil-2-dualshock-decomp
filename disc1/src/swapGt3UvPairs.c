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

/**
 * Swaps the two u16 fields at offsets 0x18 and 0x24 in each 0x28-byte primitive of a GT3 packet list
 * (n_poly * 2 primitives read from the TMD header); the GT3 counterpart of swapGt4UvPairs.
 */
void swapGt3UvPairs(void *pTmd, u8 *pPacket) {
    s32 primCount;
    u16 tmp;
    u8 *pPrim;

    primCount = M2C_FIELD(pTmd, s32 *, 0x14) * 2;
    pPrim = pPacket;
    while (primCount-- != 0) {
        tmp = *(u16 *) (pPrim + 0x18);
        *(u16 *) (pPrim + 0x18) = *(u16 *) (pPrim + 0x24);
        *(u16 *) (pPrim + 0x24) = tmp;
        pPrim += 0x28;
    }
}
