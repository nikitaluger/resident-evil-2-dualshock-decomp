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

void prepareSpritePrimitive(s32); /* matched callee */
s32 loadSelectSpritePrimitive(s32); /* matched callee */
s32 getSelectSpritePrimitive(s32); /* matched callee */
M2C_UNK setupGpuPrimitive(void *, s32);                 /* extern */
extern u8 gSpriteTexPage[];
extern u8 gSpriteTexClut;

/**
 * Builds the GPU primitive for the next TIM texture image: allocates a
 * descriptor from the sprite buffer, fills its texture-page and CLUT packets
 * from the shared page/CLUT cursors, advances those cursors by the image size
 * and finishes the sprite.
 */
void loadTimImage(s32 primBase) {
    u8 desc[0x18];
    s16 *pTpage;
    s16 pageX;
    s16 tpageX;
    s16 primWidth;
    s32 pageAdvance;
    void *pDesc;

    loadSelectSpritePrimitive(primBase);
    pDesc = getSelectSpritePrimitive((s32) desc);
    pTpage = M2C_FIELD(pDesc, s16 **, 0xC);
    pageX = gSpriteTexPage[0] << 6;
    if ((u8) gSpriteTexPage[0] >= 0x10U) {
        tpageX = pageX - 0x400;
    } else {
        tpageX = pageX;
    }
    M2C_FIELD(pTpage, s16 *, 0) = tpageX;
    M2C_FIELD(M2C_FIELD(pDesc, M2C_UNK **, 0xC), s16 *, 2) = (s16) (((u8) gSpriteTexPage[0] >= 0x10U) << 8);
    setupGpuPrimitive(M2C_FIELD(pDesc, M2C_UNK **, 0xC), M2C_FIELD(pDesc, s32 *, 0x10));
    primWidth = M2C_FIELD(M2C_FIELD(pDesc, M2C_UNK **, 0xC), s16 *, 4);
    pageAdvance = primWidth + 0x3F;
    if (pageAdvance < 0) {
        pageAdvance = primWidth + 0x7E;
    }
    gSpriteTexPage[0] += pageAdvance >> 6;
    if (M2C_FIELD(pDesc, s32 *, 8) != 0) {
        M2C_FIELD(M2C_FIELD(pDesc, M2C_UNK **, 4), s16 *, 2) = (s16) (gSpriteTexClut + 0x1E0);
        setupGpuPrimitive(M2C_FIELD(pDesc, M2C_UNK **, 4), M2C_FIELD(pDesc, s32 *, 8));
        gSpriteTexClut += M2C_FIELD(M2C_FIELD(pDesc, M2C_UNK **, 4), u8 *, 6);
    }
    prepareSpritePrimitive(0);
}
