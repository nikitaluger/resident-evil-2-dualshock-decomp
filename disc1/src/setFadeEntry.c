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

extern u8 gCbufId;
extern char gFadeWork[];

/**
 * Writes one fade slot's target level, colour and optional clip rectangle into the fade work area. The
 * slot's saved alpha byte becomes the high byte of the colour, which is stored through the current
 * draw buffer's offset; without a rectangle the slot gets the default full-screen one.
 */
void setFadeEntry(u32 slot, u32 level, u32 rgb, void *rect) {
    u32 color;
    u8 alpha;
    s8 *pFade;

    pFade = (s8 *)gFadeWork + slot * 0x4C;
    alpha = M2C_FIELD(pFade, u8 *, 0x13);
    M2C_FIELD(pFade, s16 *, 0) = (s16)level;
    color = rgb | alpha << 0x18;
    M2C_FIELD(pFade, s32 *, (gCbufId * 0x10) + 0x10) = color;
    if (rect != NULL) {
        M2C_FIELD(pFade, s32 *, 0x44) = M2C_FIELD(rect, s32 *, 0);
        M2C_FIELD(pFade, s32 *, 0x48) = M2C_FIELD(rect, s32 *, 4);
    } else {
        M2C_FIELD(pFade, s32 *, 0x44) = 0;
        M2C_FIELD(pFade, s32 *, 0x48) = 0xF00140;
    }
}
