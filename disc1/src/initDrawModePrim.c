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

s32 get_mode(M2C_UNK, M2C_UNK, s32);           /* extern */
s32 makeTexWindow(s32);                             /* extern */

/* GPU draw-mode primitive: a 4-byte primitive tag (24-bit link address + length
 * byte) followed by the draw-mode and texture-window command words. */
typedef struct DrawModePrim {
    /* 0x0 */ u8 tagAddr[3];
    /* 0x3 */ u8 tagLen;
    /* 0x4 */ u32 mode;
    /* 0x8 */ u32 texWindow;
} DrawModePrim;

/**
 * Initialises a GPU draw-mode primitive: sets the tag length to two words, builds the draw-mode word
 * from the dither flags and texture page (get_mode), and the texture-window word from the RECT
 * (makeTexWindow).
 */
void initDrawModePrim(DrawModePrim *p, s32 dfe, s32 dtd, s32 tpage, s32 tw) {
    p->tagLen = 2;
    p->mode = get_mode(dfe, dtd, tpage & 0xFFFF);
    p->texWindow = makeTexWindow(tw);
}
