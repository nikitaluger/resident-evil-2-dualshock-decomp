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

void DrawSync(s32 arg0);
void Mapping_tim(void *arg0);
void Mapping_tmd(s32 arg0, void *arg1, s32 arg2, s32 arg3);
s32 setPartsWork(void *arg0, s32 arg1);
s32 linkPartsWork(void *arg0, s32 arg1, void *arg2, s32 arg3);
extern u8 gTimVramXCursor;
extern u8 gTimClutYCursor;

/**
 * Loads one enemy model from a data block: stores the TMD, KAN and section-0 pointers in the work
 * struct, uploads the TIM texture at the given texture page/CLUT, remaps the TMD with the same
 * attributes, then allocates the parts array over the TIM section and links the skeleton. Returns the
 * parts-array address.
 */
u32 initEnemyPartsModel(s8 *pWork, u32 pDataBlock, u8 Tpage, u8 Clut) {
    s32 *pSectionOfs;
    s32 *pTmdTop;
    u32 pTimSection;

    pSectionOfs = (s32 *)(pDataBlock + *(s32 *)pDataBlock);
    M2C_FIELD(pWork, s32 **, 0x17C) = (s32 *)(pDataBlock + pSectionOfs[0]);
    M2C_FIELD(pWork, s32 **, 0x108) = (s32 *)(pDataBlock + pSectionOfs[1]);
    M2C_FIELD(pWork, u8 *, 0x105) = Clut;
    M2C_FIELD(pWork, u8 *, 0x104) = Tpage;
    M2C_FIELD(pWork, s32 **, 0x14) = (s32 *)(pDataBlock + pSectionOfs[2]);
    gTimClutYCursor = Clut;
    gTimVramXCursor = Tpage;
    do { Mapping_tim((void *)(pDataBlock + pSectionOfs[3])); } while (0);
    DrawSync(0);
    Mapping_tmd(1, M2C_FIELD(pWork, s32 **, 0x14), Tpage, Clut);
    pTmdTop = M2C_FIELD(pWork, s32 **, 0x14);
    M2C_FIELD(pWork, s32 **, 0x14) = pTmdTop + 3;
    M2C_FIELD(pWork, s32 **, 0x1C) = pTmdTop + 10;
    pTimSection = pDataBlock + pSectionOfs[3];
    pDataBlock = -(-(pTimSection + 4) + 4);
    linkPartsWork(pWork, setPartsWork(pWork, pTimSection), M2C_FIELD(pWork, s32 **, 0x108), 1);
    M2C_FIELD(pWork, s16 *, 0x1DE) = 0x1000;
    return pDataBlock;
}
