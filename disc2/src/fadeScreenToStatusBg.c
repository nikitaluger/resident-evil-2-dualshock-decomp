/* identical to func_801C1754 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK fadeSet(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fadeAdjust(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK stopFade(M2C_UNK);                     /* extern */
s32 fadeGetStatus(M2C_UNK);                         /* extern */
M2C_UNK taskSleep(M2C_UNK);                     /* extern */
extern s32 gSysFlag;
extern s8 gStatusScreenBgFlag;
extern s8 gBgChangeFlag;

/**
 * Runs a fade transition sequence and, unless skipBgChange is set or the system flag blocks it, marks
 * the status screen background for update.
 */
void fadeScreenToStatusBg(s32 skipBgChange) {
    stopFade(1);
    stopFade(2);
    stopFade(3);
    fadeSet(0x200, 0x1800, 7, 1);
loop_1:
    if (fadeGetStatus(0) == 0) {
        taskSleep(1);
        goto loop_1;
    }
    fadeSet(0x200, 0, 7, 1);
    fadeAdjust(0, 0x7FFF, 0xFFFFFF, 0);
    taskSleep(1);
    if ((skipBgChange == 0) && !(gSysFlag & 0x200000)) {
        gStatusScreenBgFlag = 2;
        gBgChangeFlag = 2;
    }
}
