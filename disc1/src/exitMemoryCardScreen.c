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

M2C_UNK setFadeMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK setFadeEntry(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK clearFadeSlot(M2C_UNK);                     /* extern */
s32 isFadeDone(M2C_UNK);                         /* extern */
M2C_UNK TaskSleep(M2C_UNK);                     /* extern */
extern s32 gSystemFlg;
extern s8 gMainVloop;
extern s8 gBgChangeFlag;

/**
 * Ends memory card access: resets fade slots 1-3, configures the fade mode, waits until fade slot 0
 * reports done, then applies the final fade entry. When leaving the save screen (mode 0) with the
 * ending flag clear, it also restarts the main loop timing.
 */
void exitMemoryCardScreen(s32 mode) {
    clearFadeSlot(1);
    clearFadeSlot(2);
    clearFadeSlot(3);
    setFadeMode(0x200, 0x1800, 7, 1);
loop_1:
    if (isFadeDone(0) == 0) {
        TaskSleep(1);
        goto loop_1;
    }
    setFadeMode(0x200, 0, 7, 1);
    setFadeEntry(0, 0x7FFF, 0xFFFFFF, 0);
    TaskSleep(1);
    if ((mode == 0) && !(gSystemFlg & 0x200000)) {
        gMainVloop = 2;
        gBgChangeFlag = 2;
    }
}
