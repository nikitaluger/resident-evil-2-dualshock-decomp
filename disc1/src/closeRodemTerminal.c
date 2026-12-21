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

void releaseCdAsyncSlot(void);
void TaskSleep(s32 arg0);
void clearCdAsyncSlotFlag(s32 arg0);
s32 rodemWindowAnimate(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void stageSoundEffect(u32 arg0, s32 arg1);
extern s32 gRodemBufPtr;
extern u8 gNextCutNo;
extern u8 D_800D4234;
extern u8 gRodemTerminalState;
extern u8 gRodemWindowClosing;
extern u8 gMainVloop;
extern u8 gBgChangeFlag;
extern void *gRodemWorkBuf;

/**
 * Closes the RODEM terminal: when asked, plays the close sound and animates the window shut while
 * sleeping until it finishes, then releases the terminal's RODEM buffer space, restores the next cut
 * number and resets the terminal state before returning to the main loop.
 */
void closeRodemTerminal(u32 closeFlag) {
    s8 *pWork;

    pWork = (s8 *)gRodemWorkBuf;
    if (closeFlag != 0) {
        stageSoundEffect(0x02070000, 0);
        gRodemWindowClosing = 1;
        while (rodemWindowAnimate(0xC, 10, 0xFC, 0x8B) != 0) {
            TaskSleep(1);
        }
    }
    D_800D4234 = 0;
    gRodemTerminalState = 0;
    gRodemBufPtr -= 0x53E0;
    gNextCutNo = M2C_FIELD(pWork, u8 *, 0x2DD);
    gBgChangeFlag = 1;
    gMainVloop = 2;
    clearCdAsyncSlotFlag(0);
    releaseCdAsyncSlot();
}
