/* identical to func_8003A8CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Initialises one message-window character sprite record from a 16-byte source entry: copies the
 * position/size words, builds the UV word adding the 0x7B40 CLUT base to the entry's palette field,
 * and packs the four attribute bytes into the last word.
 */
void initMessageSpriteRecord(void *pDst, void *pSrc) {
    M2C_FIELD(pDst, s32 *, 0) = (s32) M2C_FIELD(pSrc, s32 *, 0);
    M2C_FIELD(pDst, s32 *, 4) = (s32) M2C_FIELD(pSrc, s32 *, 4);
    M2C_FIELD(pDst, s32 *, 8) = (s32) (M2C_FIELD(pSrc, s32 *, 8) + ((M2C_FIELD(pSrc, u16 *, 0xA) + 0x7B40) << 0x10));
    M2C_FIELD(pDst, s32 *, 0xC) = (s32) (M2C_FIELD(pSrc, u8 *, 0xC) + (M2C_FIELD(pSrc, u8 *, 0xD) << 8) + (M2C_FIELD(pSrc, u8 *, 0xE) << 0x10) + (M2C_FIELD(pSrc, u8 *, 0xF) << 0x18));
}
