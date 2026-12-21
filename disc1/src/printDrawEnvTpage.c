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

extern M2C_UNK gFmtDrawEnvTpage;
extern M2C_UNK (*gGpuPrintf)(M2C_UNK *, s32, s32, s32, s32);

/**
 * Debug dump of a DRAWENV texture-page word: extracts four fields from the low 16 bits (texture depth,
 * semi-transparency mode, and two packed base/flag bits) and prints them through the GPU printf hook
 * with the "tpage: (%d,%d,%d,%d)" format.
 */
void printDrawEnvTpage(s32 tpageReg) {
    u32 tpage;

    tpage = tpageReg & 0xFFFF;
    gGpuPrintf(&gFmtDrawEnvTpage, (tpage >> 7) & 3, (tpage >> 5) & 3, (tpage << 6) & 0x7C0, ((tpage * 0x10) & 0x100) + ((tpage >> 2) & 0x200));
}
