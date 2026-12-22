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

void closeTaskHandle(s32 handle);                          /* extern */
void switchToKernel(u32 entry);                             /* extern */
s32 EnterCriticalSection(void);                            /* extern */
s32 ExitCriticalSection(void);                             /* extern */
extern TaskControl *gCurrentTask;

/**
 * Retires the running task: clears its status word, closes the kernel handle
 * it registered (TaskControl.id) inside a critical section, then switches
 * back to the kernel.
 */
void taskExit(void) {
    TaskControl *task = gCurrentTask;

    task->status = 0;
    EnterCriticalSection();
    closeTaskHandle(task->id);
    ExitCriticalSection();
    switchToKernel(0xFF000000);
}
