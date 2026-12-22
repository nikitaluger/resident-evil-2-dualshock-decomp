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
u32 CdRead(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
M2C_UNK buildHeadParts(void *arg0, void *arg1);
M2C_UNK initSelectPlayerTexture(void *arg0, s32 arg1);
extern u8 gTimVramXCursor;
extern u8 gTimClutYCursor;
extern s32 gPlPartsWorkPtr;
extern s8 gSelectMenuState;
extern u8 gMemCardFindDs[];
extern s32 checkMemoryCard;

/**
 * Loads one player model for the Extreme Battle character-select screen: reads the
 * model file into the heap, points the player's work struct at its TMD/TIM sections,
 * uploads and remaps the texture, then builds and links the skeleton parts. Models
 * with Id 0xE also get their extra head vertex arrays built. Returns the heap pointer
 * past the data just consumed.
 */
s32 initSelectPlayerModel(s8 *pEm, u32 pHeap, u8 Tpage, u8 Clut) {
    s32 *pSectionOffset;
    s32 *pTmd;
    u32 pTim;

    CdRead(*(u16 *)((s8 *)&checkMemoryCard + 0x90 + (gSelectMenuState * 2)), (u32 *)pHeap, 0, gMemCardFindDs);
    pSectionOffset = (s32 *)(pHeap + *(s32 *)pHeap);
    M2C_FIELD(pEm, s32 **, 0x17C) = (s32 *)(pHeap + pSectionOffset[0]);
    M2C_FIELD(pEm, s32 **, 0x108) = (s32 *)(pHeap + pSectionOffset[1]);
    M2C_FIELD(pEm, u8 *, 0x105) = Clut;
    M2C_FIELD(pEm, u8 *, 0x104) = Tpage;
    M2C_FIELD(pEm, s32 **, 0x14) = (s32 *)(pHeap + pSectionOffset[2]);
    gTimClutYCursor = Clut;
    gTimVramXCursor = Tpage;
    do { Mapping_tim((void *)(pHeap + pSectionOffset[3])); } while (0);
    DrawSync(0);
    Mapping_tmd(1, M2C_FIELD(pEm, s32 **, 0x14), Tpage, Clut);
    pTmd = M2C_FIELD(pEm, s32 **, 0x14);
    M2C_FIELD(pEm, s32 **, 0x14) = pTmd + 3;
    M2C_FIELD(pEm, s32 **, 0x1C) = pTmd + 10;
    pHeap = pHeap + pSectionOffset[3];
    if (M2C_FIELD(pEm, u8 *, 8) == 0xE) {
        pTim = pHeap;
        pHeap += 0x2800;
    }
    pHeap = setPartsWork(pEm, pHeap);
    gPlPartsWorkPtr = pHeap;
    pHeap = linkPartsWork(pEm, pHeap, M2C_FIELD(pEm, s32 **, 0x108), 1);
    if (M2C_FIELD(pEm, u8 *, 8) == 0xE) {
        buildHeadParts(pEm, (void *)pTim);
        *M2C_FIELD(pEm, s32 **, 0x198) |= 0x4000;
    }
    M2C_FIELD(pEm, s16 *, 0x1DE) = 0x1000;
    initSelectPlayerTexture(pEm, pHeap);
    return pHeap;
}
