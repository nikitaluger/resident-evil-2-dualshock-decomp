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

extern s16 gSceWorkVars[];

/**
 * SCD opcode handler: reads the destination and source work-variable indices from the 3-byte command,
 * advances the command cursor past it, copies gSceWorkVars[src] into gSceWorkVars[dst] and returns 1
 * so the task keeps running.
 */
s32 execSceWorkVarCopy(void *pTask) {
    u8 dstNo;
    u8 srcNo;
    u8 *pCmd;

    pCmd = M2C_FIELD(pTask, u8 **, 0x1C);
    dstNo = pCmd[1];
    srcNo = pCmd[2];
    M2C_FIELD(pTask, u8 **, 0x1C) = pCmd + 3;
    gSceWorkVars[dstNo] = gSceWorkVars[srcNo];
    return 1;
}
