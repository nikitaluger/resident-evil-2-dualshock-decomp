/* identical to runSelectConfirmSequence in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
s32 fadeGetStatus(M2C_UNK);                         /* extern */
M2C_UNK taskSleep(M2C_UNK);                     /* extern */
M2C_UNK drawSelectScreenModels();                            /* extern */
M2C_UNK updateMotionWorks();                            /* extern */
M2C_UNK updateSelectScreenTextSequence();                            /* extern */
extern M2C_UNK gMotionWork;
extern s8 g_selectCursor;
extern M2C_UNK gSelectCameraData;

/**
 * Plays the select-screen confirmation sequence for the current cursor choice by setting the chosen
 * motion work state, fading out while updating the scene, then fading back in and advancing the select
 * state.
 */
void runSelectConfirmSequence(void) {
    s8 mode;
    void *motionWork;

    motionWork = *(&gMotionWork + g_selectCursor);
    if (g_selectCursor != 0) {
        M2C_FIELD(motionWork, s32 *, 0x14C) = 2;
        mode = 3;
    } else {
        M2C_FIELD(motionWork, s32 *, 0x14C) = 1;
        mode = 1;
    }
    M2C_FIELD(motionWork, s8 *, 6) = mode;
    fadeSet(0x100, -0x400, 7, 1);
loop_4:
    if (fadeGetStatus(0) == 0) {
        updateMotionWorks();
        drawSelectScreenModels();
        updateSelectScreenTextSequence();
        taskSleep(1);
        goto loop_4;
    }
    fadeSet(0x200, 0xC00, 7, 1);
    M2C_FIELD(&gSelectCameraData, s8 *, 0x40) = 4;
}
