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

s32 cardInfo(s32 chan);
extern void *gSelectMenuWork;

/**
 * Polls the memory card in the given port: asks the card BIOS about the port
 * and, when it accepts, latches the poll flag at MWORK+0x1D and returns the
 * card flag at MWORK+0x1E. Returns 0 when the BIOS call fails.
 */
s32 cardPoll(s32 port) {
    u8 *pMwork;

    pMwork = gSelectMenuWork;
    if (cardInfo(port * 0x10) != 0) {
        pMwork[0x1D] = 1;
        return pMwork[0x1E] != 0;
    }
    return 0;
}
