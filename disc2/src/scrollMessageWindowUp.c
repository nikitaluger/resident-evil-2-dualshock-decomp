/* identical to func_8003A5A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void memCopyBytes(u8 *, u8 *, s32); /* matched callee */
extern void *gMessageWork;

/**
 * Scrolls the message window text and color-attribute grids up by one 30-byte row, then clears the
 * bottom row (spaces for text, zeros for attributes).
 */
void scrollMessageWindowUp(void) {
    s32 textDst;
    s32 textSrc;
    s32 attrDst;
    s32 attrSrc;
    u32 row;
    void *msgWork;
    void *unused;

    msgWork = gMessageWork;
    row = 0;
    attrSrc = 0x18A;
    attrDst = 0x16C;
    textSrc = 0x22;
    textDst = 4;
    do {
        memCopyBytes(msgWork + textDst, msgWork + textSrc, 0x1E);
        memCopyBytes(msgWork + attrDst, msgWork + attrSrc, 0x1E);
        attrSrc += 0x1E;
        attrDst += 0x1E;
        textSrc += 0x1E;
        row += 1;
        textDst += 0x1E;
    } while (row < 0xBU);
    row = 0;
    do {
        M2C_FIELD(msgWork + row, s8 *, 0x14E) = 0x20;
        M2C_FIELD(msgWork + row, s8 *, 0x2B6) = 0;
        row += 1;
    } while (row < 0x1EU);
}




