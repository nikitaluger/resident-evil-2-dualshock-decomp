/* identical to func_80094C34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK waitMdecSync();                            /* extern */
extern s32 *g_mdecInMadr;
extern s32 *g_mdecInBcr;
extern s32 *g_mdecInChcr;
extern s32 *g_mdecOutMadr;
extern s32 *g_mdecStat;

/**
 * Sends a block to the MDEC via DMA: waits for sync, sets control bits, programs output/input DMA
 * addresses and block count from the buffer header, then starts the transfer.
 */
void mdecDmaSend(s32 *data, u32 size) {
    waitMdecSync();
    *g_mdecStat |= 0x88;
    *g_mdecInMadr = (s8 *) data + 4;
    *g_mdecInBcr = ((size >> 5) << 0x10) | 0x20;
    *g_mdecOutMadr = *data;
    *g_mdecInChcr = 0x01000201;
}
