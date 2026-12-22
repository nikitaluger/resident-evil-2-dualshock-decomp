/* identical to selectScreenExitTask in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void taskExit(void); /* matched callee */
M2C_UNK bgSetMode(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK taskSignal(M2C_UNK);                     /* extern */
M2C_UNK stopAllSeqAndCloseVabs();                            /* extern */
M2C_UNK bgmFadeSet(M2C_UNK, M2C_UNK);            /* extern */
extern u8 gSelectedOption;
extern s8 gSelectScreenFlag;
extern s8 gSelectCursor;
extern M2C_UNK gSelectSlotTable;

/**
 * Exits the select-screen task: fades BGM out, closes all sequences/VABs,
 * records the cursor-selected table byte into gSelectedOption, resets the
 * background modes, clears the select-screen flag, then signals and exits
 * the current task.
 */
void selectScreenExitTask(void) {
    bgmFadeSet(0x1E, 0x18);
    stopAllSeqAndCloseVabs();
    gSelectedOption = *((s8 *)((s8 *)&gSelectSlotTable + 0x86 + (gSelectCursor * 0x14)));
    bgSetMode(2, 0);
    bgSetMode(1, 0);
    gSelectScreenFlag = 0;
    taskSignal(0);
    taskExit();
}
