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

M2C_UNK CdRead(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK uploadTim(M2C_UNK);                     /* extern */
extern s16 gTimVramXCursor;
extern M2C_UNK gMemCardSearchSuffix;

extern char gMemCardFindBio2[];
/* Loads select-menu data from CD (two CdRead calls into buffers at 0x80198000 and 0x80100000, using product-code globals gMemCardSearchSuffix/gMemCardFindBio2), sets gTimVramXCursor to 0xF1A, then uploads the TIM texture at 0x80100000 via uploadTim. */ void loadSelectMenuTimData(void) {
    CdRead(0xCF, 0x80198000, 0, &gMemCardSearchSuffix);
    CdRead(0xD0, 0x80100000, 0, gMemCardFindBio2 /* not null-terminated */);
    gTimVramXCursor = 0xF1A;
    uploadTim(0x80100000);
}
