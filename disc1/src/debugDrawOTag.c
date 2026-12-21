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

extern M2C_UNK D_80012614;
extern void *pGpuJumpTable;
extern M2C_UNK (*gGpuPrintf)(M2C_UNK *, s32);
extern u8 gDebugPrintLevel;

/**
 * Debug helper: if the debug print level is high enough, prints the OT address,
 * then calls the GPU jump-table function at slot 8 with the slot-0x18 function
 * pointer, the OT address, and two zeros.
 */
void debugDrawOTag(s32 otAddr) {
    if ((u8) gDebugPrintLevel >= 2U) {
        gGpuPrintf(&D_80012614, otAddr);
    }
    M2C_FIELD(pGpuJumpTable, M2C_UNK (**)(s32, s32, M2C_UNK, M2C_UNK), 8)(M2C_FIELD(pGpuJumpTable, s32 *, 0x18), otAddr, 0, 0);
}
