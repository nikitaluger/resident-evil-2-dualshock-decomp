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
 * SCD 'if' opcode handler dispatched from execSceTasks. It advances the command cursor past the 4-byte
 * header, pushes the if-target address (the next command plus the u16 offset at +2) onto the task's
 * return stack, bumps the per-subtask if-nesting counter and always returns 1 so the task keeps
 * running.
 */
s32 execSceIf(void *pTask) {
    u8 *pCmd;
    s8 *pIfCtr;
    u32 jumpAddr;
    u32 *pStack;

    pCmd = M2C_FIELD(pTask, u8 **, 0x1C);
    pIfCtr = (s8 *) pTask + (s8) M2C_FIELD(pTask, s8 *, 2);
    M2C_FIELD(pTask, u8 **, 0x1C) = pCmd + 4;
    jumpAddr = (u32) M2C_FIELD(pTask, u8 **, 0x1C) + M2C_FIELD(pCmd, u16 *, 2);
    pIfCtr[4] += 1;
    pStack = M2C_FIELD(pTask, u32 **, 0x140);
    M2C_FIELD(pTask, u32 **, 0x140) = pStack + 1;
    *pStack = jumpAddr;
    return 1;
}
