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
 * Copies one 16-byte Rodem terminal layout entry from src to dst: the two rectangle words, the
 * texture-page/CLUT word at 8 biased by the entry's 0xA value plus 0x7B40, and the four bytes at 0xC
 * packed into a word. openRodemTerminal calls it to expand gRodemEntryTable into the terminal work
 * buffer.
 */
void copyRodemTerminalEntry(void *dst, void *src) {
    M2C_FIELD(dst, s32 *, 0) = (s32) M2C_FIELD(src, s32 *, 0);
    M2C_FIELD(dst, s32 *, 4) = (s32) M2C_FIELD(src, s32 *, 4);
    M2C_FIELD(dst, s32 *, 8) = (s32) (M2C_FIELD(src, s32 *, 8) + ((M2C_FIELD(src, u16 *, 0xA) + 0x7B40) << 0x10));
    M2C_FIELD(dst, s32 *, 0xC) = (s32) (M2C_FIELD(src, u8 *, 0xC) + (M2C_FIELD(src, u8 *, 0xD) << 8) + (M2C_FIELD(src, u8 *, 0xE) << 0x10) + (M2C_FIELD(src, u8 *, 0xF) << 0x18));
}
