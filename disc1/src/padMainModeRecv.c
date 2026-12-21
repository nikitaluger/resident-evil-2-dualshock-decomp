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

extern M2C_UNK (*pPadResetSlot)();

/**
 * Main-mode receive handler for a pad port. When the port's mode-match flag (unk53) is set it reports
 * success (returns 1) for request type 2, otherwise marks the request as failed (unk46 = 0xFE) and
 * returns 0. When the flag is clear it resets the port slot through the pPadResetSlot callback and
 * returns 0.
 */
s32 padMainModeRecv(void *port) {
    if (M2C_FIELD(port, u8 *, 0x53) != 0) {
        if (M2C_FIELD(port, u8 *, 0x46) == 2) {
            return 1;
        }
        M2C_FIELD(port, u8 *, 0x46) = 0xFEU;
        goto block_5;
    }
    pPadResetSlot();
block_5:
    return 0;
}
