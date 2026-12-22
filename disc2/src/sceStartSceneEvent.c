/* identical to func_800538A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 initSceneTask(u32, u32);

/**
 * Handles a scene-event start instruction: reads the task level and event number from the task's
 * script stream, advances the script pointer past the 4-byte instruction, and hands both values to
 * initSceneTask. Always returns 1.
 */
s32 sceStartSceneEvent(void *pTask) {
    u8 *pScript;
    u8 eventNo;
    u8 taskLevel;

    pScript = M2C_FIELD(pTask, u8 **, 0x1C);
    taskLevel = pScript[1];
    eventNo = pScript[3];
    M2C_FIELD(pTask, u8 **, 0x1C) = pScript + 4;
    initSceneTask((u32) taskLevel, (u32) eventNo);
    return 1;
}
