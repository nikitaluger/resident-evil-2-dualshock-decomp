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

extern M2C_UNK gClearOTagRMsg;
extern void *pGpuJumpTable;
extern M2C_UNK (*gGpuPrintf)(M2C_UNK *, s32 *, M2C_UNK);
extern u8 gDebugPrintLevel;
extern M2C_UNK gOtTerminator;

/**
 * Clears an ordering table through the GPU hook table: optionally debug-prints
 * the ClearOTagR(ot, count) call, runs the DMA OTC chain builder (gpuSendOtc),
 * then points the first entry at the shared terminator tag and returns ot.
 */
s32 * clearOrderingTable(s32 *ot, M2C_UNK count) {
    if ((u8) gDebugPrintLevel >= 2U) {
        gGpuPrintf(&gClearOTagRMsg, ot, count);
    }
    M2C_FIELD(pGpuJumpTable, M2C_UNK (**)(s32 *, M2C_UNK), 0x2C)(ot, count);
    *ot = (s32) &gOtTerminator & 0xFFFFFF;
    return ot;
}
