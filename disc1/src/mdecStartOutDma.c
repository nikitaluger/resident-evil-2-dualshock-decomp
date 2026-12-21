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

M2C_UNK mdecWaitOutSync();                            /* extern */
extern s32 *pMdecOutDmaMadr;
extern s32 *pMdecOutDmaBcr;
extern s32 *pMdecOutDmaChcr;
extern s32 *pDmaControl;

/**
 * Start the MDEC output DMA to dstAddr for wordCount 32-bit words: wait for the previous transfer,
 * enable the MDEC in/out DMA channels, then program MADR, BCR (0x20-word blocks) and CHCR.
 */
void mdecStartOutDma(s32 dstAddr, u32 wordCount) {
    mdecWaitOutSync();
    *pDmaControl |= 0x88;
    *pMdecOutDmaChcr = 0;
    *pMdecOutDmaMadr = dstAddr;
    *pMdecOutDmaBcr = ((wordCount >> 5) << 0x10) | 0x20;
    *pMdecOutDmaChcr = 0x01000200;
}
