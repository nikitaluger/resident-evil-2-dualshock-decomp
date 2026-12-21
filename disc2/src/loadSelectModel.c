/* identical to loadSelectModel in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void prepareSpritePrimitive(s32 arg0);
void loadTimImage(void *arg0);
void setTmdTexture(s32 arg0, void *arg1, s32 arg2, s32 arg3);
s32 setupEnemyPartsWork(void *arg0, s32 arg1);
s32 linkEnemyPartsWork(void *arg0, s32 arg1, void *arg2, s32 arg3);
u32 cdReadSectors(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
M2C_UNK buildPartsVertices(void *arg0, void *arg1);
M2C_UNK loadSelectModelSprites(void *arg0, s32 arg1);
extern u8 gSpriteTexPage;
extern u8 gSpriteTexClut;
extern s32 g_partsData;
extern s8 g_selectCursor;
extern u8 D_801BFA20[];
extern s32 D_801C3A98;

/* CD file number of the model shown at each select cursor position. */
#define SelectModelFileNo(i) (((u16 *)((s8 *)&D_801C3A98 + 0x90))[i])

/**
 * Loads one select-screen character model from CD into the heap and initialises
 * it: the file header's offset table points at the TIM image, its CLUT, the TMD
 * model and the TIM data that follows. The texture page/CLUT are recorded both in
 * the enemy work and as the current drawing state, the TMD primitives are stamped
 * with them, and the model's parts work is set up and linked. Model id 0xE carries
 * an extra 0x2800-byte vertex block which is built here. Finally the character's
 * sprite primitives are loaded. Returns the heap pointer past the consumed data.
 */
s32 loadSelectModel(s8 *pEm, u32 pHeap, u8 Tpage, u8 Clut) {
    s32 *pFileOfs;
    s32 *pTmdTop;
    u32 pTimData;

    cdReadSectors(SelectModelFileNo(g_selectCursor), (u32 *)pHeap, 0, D_801BFA20);
    pFileOfs = (s32 *)(pHeap + *(s32 *)pHeap);
    M2C_FIELD(pEm, s32 **, 0x17C) = (s32 *)(pHeap + pFileOfs[0]);
    M2C_FIELD(pEm, s32 **, 0x108) = (s32 *)(pHeap + pFileOfs[1]);
    M2C_FIELD(pEm, u8 *, 0x105) = Clut;
    M2C_FIELD(pEm, u8 *, 0x104) = Tpage;
    M2C_FIELD(pEm, s32 **, 0x14) = (s32 *)(pHeap + pFileOfs[2]);
    gSpriteTexClut = Clut;
    gSpriteTexPage = Tpage;
    do { loadTimImage((void *)(pHeap + pFileOfs[3])); } while (0);
    prepareSpritePrimitive(0);
    setTmdTexture(1, M2C_FIELD(pEm, s32 **, 0x14), Tpage, Clut);
    pTmdTop = M2C_FIELD(pEm, s32 **, 0x14);
    M2C_FIELD(pEm, s32 **, 0x14) = pTmdTop + 3;
    M2C_FIELD(pEm, s32 **, 0x1C) = pTmdTop + 10;
    pHeap = pHeap + pFileOfs[3];
    if (M2C_FIELD(pEm, u8 *, 8) == 0xE) {
        pTimData = pHeap;
        pHeap += 0x2800;
    }
    pHeap = setupEnemyPartsWork(pEm, pHeap);
    g_partsData = pHeap;
    pHeap = linkEnemyPartsWork(pEm, pHeap, M2C_FIELD(pEm, s32 **, 0x108), 1);
    if (M2C_FIELD(pEm, u8 *, 8) == 0xE) {
        buildPartsVertices(pEm, (void *)pTimData);
        *M2C_FIELD(pEm, s32 **, 0x198) |= 0x4000;
    }
    M2C_FIELD(pEm, s16 *, 0x1DE) = 0x1000;
    loadSelectModelSprites(pEm, pHeap);
    return pHeap;
}
