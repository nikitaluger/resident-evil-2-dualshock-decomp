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

extern char gGame[];
extern u8 gCbufId;
extern char gLineScreen[];

/**
 * Inserts the line-screen primitive into an ordering-table bucket: picks the OT bucket from the OT
 * number, priority and current frame-buffer id, links the primitive at the head of that bucket, and
 * records the primitive's tag, primitive pointer and OT bucket in the line-screen work area.
 */
void beginLineScreenOt(u32 otIndex, u32 prio) {
    s8 *pGame;
    s8 *pLineScreen;
    s32 *pOt;
    s32 *pPrim;
    u32 cbufId;

    pGame = (s8 *)gGame;
    pLineScreen = (s8 *)gLineScreen;
    cbufId = gCbufId;
    switch (otIndex) {
    case 0:
        pOt = (s32 *)(pGame + (cbufId << 5) + prio * 4);
        break;
    case 1:
        pOt = (s32 *)(pGame + 0x44 + (cbufId << 12) + prio * 4);
        break;
    case 2:
        pOt = (s32 *)(pGame + 0x2048 + (cbufId << 6) + prio * 4);
        break;
    }
    pPrim = (s32 *)(pLineScreen + 0x2D10 + cbufId * 4);
    *pPrim = (*pPrim & 0xFF000000) | (*pOt & 0xFFFFFF);
    *pOt = (*pOt & 0xFF000000) | ((s32)pPrim & 0xFFFFFF);
    M2C_FIELD(pLineScreen, s32 *, 4) = *pPrim;
    M2C_FIELD(pLineScreen, s32 **, 8) = pPrim;
    M2C_FIELD(pLineScreen, s32 **, 0xC) = pOt;
}
