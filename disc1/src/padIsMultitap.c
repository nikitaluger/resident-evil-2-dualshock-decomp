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

extern s32 pPadPorts;
extern s32 gPadMultitapFlag;

/**
 * Returns true when the pad port selected by the high nibble of padId reports controller type 8
 * (multitap), but only while the pad driver's multitap flag gPadMultitapFlag is set; otherwise returns
 * false. The type byte lives at offset 0xE8 of the 0xF0-byte pad port block.
 */
s32 padIsMultitap(s32 padId) {
    if (gPadMultitapFlag != 0) {
    return M2C_FIELD((((padId >> 4) * 0xF0) + pPadPorts), u8 *, 0xE8) == 8;
    }
    return 0;
}
