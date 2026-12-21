/* identical to sceExecKeyCommand (matched), with its names changed by decompdecomp */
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

extern u32 gKeyTrigger;

/**
 * SCE key-trigger command: reads the expected result byte and the button mask halfword from the task's
 * data stream, advances the stream by 4, and returns the expected result when the masked keys were
 * just pressed (gKeyTrigger), otherwise its inverse.
 */
s32 sceExecKeyTriggerCommand(void *pSce) {
    u8 *cmd;
    u32 expected;
    u32 result;
    u32 mask;

    cmd = M2C_FIELD(pSce, u8 **, 0x1C);
    expected = cmd[1];
    mask = M2C_FIELD(cmd, u16 *, 2);
    M2C_FIELD(pSce, u8 **, 0x1C) = cmd + 4;
    if ((gKeyTrigger & mask) != 0) {
        result = expected;
    } else {
        result = expected ^ 1;
    }
    return result;
}
