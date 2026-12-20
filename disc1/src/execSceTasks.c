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

void resetRoomState(void); /* matched callee */
M2C_UNK func_80052E7C();                            /* extern */
extern M2C_UNK gSceneTasks;

/**
 * Executes all active SCE script tasks by dispatching each task's current opcode handler from the
 * scratchpad table, handling continue/stack-return results, then finalizes room runtime state.
 */
void execSceTasks(void) {
    s32 result;
    s32 taskOffset;
    u32 taskIndex;
    void *task;
    void *stackEntry;
    void *levelPtr;

    taskIndex = 0;
    taskOffset = 0;
    do {
        task = (void *) ((s8 *) &gSceneTasks + taskOffset);
        if (M2C_FIELD(task, u8 *, 1) != 0) {
loop_2:
            result = ((s32 (*)()) *(s32 *)(0x1F800000 + (*M2C_FIELD(task, u8 **, 0x1C) * 4)))(task);
            if (result == 1) {
                goto loop_2;
            }
            if ((result != 2) && (M2C_FIELD((task + M2C_FIELD(task, s8 *, 2)), s8 *, 4) >= 0)) {
                stackEntry = M2C_FIELD(task, M2C_UNK **, 0x140);
                M2C_FIELD(task, M2C_UNK **, 0x140) = (void *) (stackEntry - 4);
                levelPtr = task + M2C_FIELD(task, s8 *, 2);
                M2C_FIELD(task, u8 **, 0x1C) = (u8 *) M2C_FIELD(stackEntry, u8 **, -4);
                M2C_FIELD(levelPtr, u8 *, 4) = (u8) (M2C_FIELD(levelPtr, u8 *, 4) - 1);
                goto loop_2;
            }
        }
        taskIndex += 1;
        taskOffset += 0x174;
    } while (taskIndex < 0xAU);
    resetRoomState();
    func_80052E7C();
}


