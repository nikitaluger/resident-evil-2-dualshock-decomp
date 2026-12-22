/* identical to func_8002CAC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
M2C_UNK cdReadSectors(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK bgSetMode(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK fadeSet(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 fadeGetStatus(M2C_UNK);                         /* extern */
M2C_UNK taskSleep(M2C_UNK);                     /* extern */
extern M2C_UNK D_80010A14;
extern s8 gSelectScreenFlag;
extern u8 g_screenTransitionPhase;

/**
 * Screen-transition worker task: raises the transition flag, switches the background mode, reads a
 * fixed CD file into memory and fades the screen out. It then signals the screen transition task
 * (phase 1) and waits for phase 2, fades back in, clears the flags and exits.
 */
void screenTransitionFadeTask(void) {
    gSelectScreenFlag = 1;
    bgSetMode(0, 0);
    cdReadSectors(0xA7, 0x80198000, 0, &D_80010A14);
    fadeSet(0x200, -0x400, 7, 0);
loop_1:
    if (fadeGetStatus(0) == 0) {
        taskSleep(1);
        goto loop_1;
    }
    g_screenTransitionPhase = 1;
    do {
        taskSleep(1);
    } while (g_screenTransitionPhase != 2);
    fadeSet(0x200, 0x400, 7, 0);
loop_6:
    if (fadeGetStatus(0) == 0) {
        taskSleep(1);
        goto loop_6;
    }
    gSelectScreenFlag = 0;
    bgSetMode(2, 0);
    g_screenTransitionPhase = 0;
    taskExit();
}
