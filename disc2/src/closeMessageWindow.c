/* identical to func_8003B918 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void taskExit(void);
void taskSleep(s32 arg0);
void taskSignal(s32 arg0);
s32 stepMessageFrameAnim(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void soundEffect(u32 arg0, s32 arg1);
extern s32 gWorkAllocPtr;
extern u8 gCurCutId;
extern u8 D_800D41EC;
extern u8 gMsgWinState;
extern u8 gMsgWinAnimDir;
extern u8 gStatusScreenBgFlag;
extern u8 gBgChangeFlag;
extern void *gMessageWork;

/**
 * Closes the message window and exits the message task. When animate is nonzero, plays the close sound
 * and animates the window shrinking before cleanup, then restores the saved cut ID, resets message
 * state, and signals the task to exit.
 */
void closeMessageWindow(u32 animate) {
    s8 *pMsg;

    pMsg = (s8 *)gMessageWork;
    if (animate != 0) {
        soundEffect(0x02070000, 0);
        gMsgWinAnimDir = 1;
        while (stepMessageFrameAnim(0xC, 10, 0xFC, 0x8B) != 0) {
            taskSleep(1);
        }
    }
    D_800D41EC = 0;
    gMsgWinState = 0;
    gWorkAllocPtr -= 0x53E0;
    gCurCutId = M2C_FIELD(pMsg, u8 *, 0x2DD);
    gBgChangeFlag = 1;
    gStatusScreenBgFlag = 2;
    taskSignal(0);
    taskExit();
}
