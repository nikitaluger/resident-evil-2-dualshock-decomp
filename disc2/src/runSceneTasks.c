/* identical to func_800536C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
M2C_UNK sceWorkClrAt();                            /* extern */
extern M2C_UNK gSceneTaskTable;

/**
 * Runs the ten scene task slots: for each active task it calls the current routine from the scratchpad
 * routine table, repeating while the routine returns 1; a finished or yielding routine pops the next
 * routine index from the task's routine stack and decrements the current event's wait counter.
 * Afterwards it resets the room state and clears the scene work.
 */
void runSceneTasks(void) {
    s32 routineResult;
    s32 taskOfs;
    u32 taskIndex;
    void *pTask;
    void *pRoutineStack;
    void *pEvent;

    taskIndex = 0;
    taskOfs = 0;
    do {
        pTask = (void *) ((s8 *) &gSceneTaskTable + taskOfs);
        if (M2C_FIELD(pTask, u8 *, 1) != 0) {
loop_2:
            routineResult = ((s32 (*)()) *(s32 *)(0x1F800000 + (*M2C_FIELD(pTask, u8 **, 0x1C) * 4)))(pTask);
            if (routineResult == 1) {
                goto loop_2;
            }
            if ((routineResult != 2) && (M2C_FIELD((pTask + M2C_FIELD(pTask, s8 *, 2)), s8 *, 4) >= 0)) {
                pRoutineStack = M2C_FIELD(pTask, M2C_UNK **, 0x140);
                M2C_FIELD(pTask, M2C_UNK **, 0x140) = (void *) (pRoutineStack - 4);
                pEvent = pTask + M2C_FIELD(pTask, s8 *, 2);
                M2C_FIELD(pTask, u8 **, 0x1C) = (u8 *) M2C_FIELD(pRoutineStack, u8 **, -4);
                M2C_FIELD(pEvent, u8 *, 4) = (u8) (M2C_FIELD(pEvent, u8 *, 4) - 1);
                goto loop_2;
            }
        }
        taskIndex += 1;
        taskOfs += 0x174;
    } while (taskIndex < 0xAU);
    resetRoomState();
    sceWorkClrAt();
}


