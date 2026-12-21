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

M2C_UNK mojiSetMessage(M2C_UNK, s32, u16, s32);      /* extern */

/**
 * AOT command handler that opens a Moji message: message number from +0, attribute from +2 plus 0x300,
 * and stop data from +4 shifted into the high half (position 0). Always returns 0.
 */
s32 openMessageFromCmd(void *pCmd) {
    mojiSetMessage(0, M2C_FIELD(pCmd, u16 *, 2) + 0x300, M2C_FIELD(pCmd, u16 *, 0), M2C_FIELD(pCmd, u16 *, 4) << 0x10);
    return 0;
}
