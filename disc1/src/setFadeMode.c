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

void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, u32 arg3, void *arg4);
extern char gFadeWork[];

/**
 * Configures one fade work entry, selected by the low byte of the attribute: stores the vertical
 * offset/level, blend mode, priority and draw-mode enables, initializes the two DR_MODE primitives
 * that pair with the double-buffered colors, sets the default 320x240 rectangle, and biases the
 * level by half the 16-bit range when the offset is negative.
 */
void setFadeMode(u16 attr, s16 add, u32 mask, u32 pri) {
    s8 *pFade;
    u16 bias;

    pFade = (s8 *)gFadeWork + (u8)attr * 0x4C;
    M2C_FIELD(pFade, s16 *, 2) = add;
    M2C_FIELD(pFade, u8 *, 4) = (u8)(attr >> 8);
    M2C_FIELD(pFade, u8 *, 8) = (u8)pri;
    if ((mask & 4) != 0) {
        M2C_FIELD(pFade, u8 *, 5) = 0xFF;
    } else {
        M2C_FIELD(pFade, u8 *, 5) = 0;
    }
    M2C_FIELD(pFade, u8 *, 6) = (mask & 2) == 0 ? 0 : 0xFF;
    if ((mask & 1) != 0) {
        M2C_FIELD(pFade, u8 *, 7) = 0xFF;
    } else {
        M2C_FIELD(pFade, u8 *, 7) = 0;
    }
    initDrawModePrim(pFade + 0x2C, 1, 0, (u32)M2C_FIELD(pFade, u8 *, 4) << 5, NULL);
    initDrawModePrim(pFade + 0x38, 1, 0, (u32)M2C_FIELD(pFade, u8 *, 4) << 5, NULL);
    M2C_FIELD(pFade, s32 *, 0x48) = 0xF00140;
    M2C_FIELD(pFade, s32 *, 0x44) = 0;
    if (0 > (s32)((s16)(s16)add << 0x10)) {
        bias = -0x8000;
        M2C_FIELD(pFade, s16 *, 0) = add + bias;
    } else {
        M2C_FIELD(pFade, s16 *, 0) = 0;
    }
}
