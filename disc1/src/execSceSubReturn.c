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

/**
 * SCD subroutine-return opcode: pops one subroutine level (Sub_ctr), restores the task's Data pointer
 * from Ret_addr[level], and points pS_SP at Stack[level][Ifel_ctr[level] + 1]. Always returns 1.
 */
s32 execSceSubReturn(void *pSce) {
    u8 subIndex;

    subIndex = M2C_FIELD(pSce, u8 *, 2) - 1;
    M2C_FIELD(pSce, u8 *, 2) = subIndex;
    M2C_FIELD(pSce, s32 *, 0x1C) = (s32) M2C_FIELD((((s8) subIndex * 4) + pSce), s32 *, 0x144);
    M2C_FIELD(pSce, M2C_UNK **, 0x140) = (void *) (pSce + (((s8) subIndex << 5) + 0xC0) + ((M2C_FIELD((pSce + (s8) subIndex), s8 *, 4) * 4) + 4));
    return 1;
}
