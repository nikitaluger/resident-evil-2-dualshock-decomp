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

extern M2C_UNK drawSyncFormat;
extern void *pGpuJumpTable;
extern M2C_UNK (*gGpuPrintf)(M2C_UNK *, s32);
extern u8 gDebugPrintLevel;

/**
 * DrawSync wrapper: when debug printing is enabled it logs the DrawSync(mode) call through gGpuPrintf,
 * then forwards mode to the GPU driver's draw-sync handler taken from the GPU jump table. mode selects
 * what to wait for (0: drawing finished, 1: command queue empty).
 */
void DrawSync(s32 mode) {
    if ((u8) gDebugPrintLevel >= 2U) {
        gGpuPrintf(&drawSyncFormat, mode);
    }
    M2C_FIELD(pGpuJumpTable, M2C_UNK (**)(s32), 0x3C)(mode);
}
