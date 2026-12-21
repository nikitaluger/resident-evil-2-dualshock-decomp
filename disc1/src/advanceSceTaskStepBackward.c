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

/* SCE task step helper (backward variant): reads a signed delta at task+2 to form a step pointer, decrements its step byte at +8, and adds 2 to the task step counter at task+0x1C; returns 1. */ s32 advanceSceTaskStepBackward(void *task) {
    void *stepPtr;

    stepPtr = task + M2C_FIELD(task, s8 *, 2);
    M2C_FIELD(stepPtr, u8 *, 8) = (u8) (M2C_FIELD(stepPtr, u8 *, 8) - 1);
    M2C_FIELD(task, s32 *, 0x1C) = (s32) (M2C_FIELD(task, s32 *, 0x1C) + 2);
    return 1;
}
