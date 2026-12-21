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

M2C_UNK mdecWaitInSync();                            /* extern */
extern s32 *pMdecInDmaMadr;
extern s32 *pMdecInDmaBcr;
extern s32 *pMdecInDmaChcr;
extern s32 *pMdecCommand;
extern s32 *pDmaControl;

/**
 * Loads a quantization table into the MDEC: waits for the input FIFO to drain, enables the
 * MDECin/MDECout DMA channels, points DMA0 at the table data (the word after the table's command
 * word), writes that command word to the MDEC, and starts a DMA of wordCount words in 32-word blocks.
 */
void mdecLoadQuantTable(s32 *quantTable, u32 wordCount) {
    mdecWaitInSync();
    *pDmaControl |= 0x88;
    *pMdecInDmaMadr = (s8 *) quantTable + 4;
    *pMdecInDmaBcr = ((wordCount >> 5) << 0x10) | 0x20;
    *pMdecCommand = *quantTable;
    *pMdecInDmaChcr = 0x01000201;
}
