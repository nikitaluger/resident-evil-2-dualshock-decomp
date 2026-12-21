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

s32 startSceTask(u32, u32);

/**
 * SCE script opcode handler: reads the task level (+1) and event number (+3) from the 4-byte script
 * record at the task's data pointer, advances that pointer past the record, and starts the scene task.
 * Returns 1 so the task keeps running.
 */
s32 execSceStartTask(void *pTask) {
    u8 *pScript;
    u8 eventNo;
    u8 taskLevel;

    pScript = M2C_FIELD(pTask, u8 **, 0x1C);
    taskLevel = pScript[1];
    eventNo = pScript[3];
    M2C_FIELD(pTask, u8 **, 0x1C) = pScript + 4;
    startSceTask((u32) taskLevel, (u32) eventNo);
    return 1;
}
