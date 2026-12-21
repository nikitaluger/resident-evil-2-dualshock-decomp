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

extern M2C_UNK gDrawSyncCallbackFmt;
extern M2C_UNK (*gGpuPrintf)(M2C_UNK *, s32);
extern u8 gDebugPrintLevel;
extern s32 gDrawSyncCallback;

/**
 * Psy-Q libgpu DrawSyncCallback: installs callback as the draw-synchronization handler and returns the
 * previously installed one. At debug print level 2 or higher it first prints the new callback's
 * address through the GPU debug printer.
 */
s32 DrawSyncCallback(s32 callback) {
    s32 oldCallback;

    if ((u8) gDebugPrintLevel >= 2U) {
        gGpuPrintf(&gDrawSyncCallbackFmt, callback);
    }
    oldCallback = gDrawSyncCallback;
    gDrawSyncCallback = callback;
    return oldCallback;
}
