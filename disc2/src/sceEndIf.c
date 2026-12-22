/* identical to func_800539A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Ends an SCE if block without a branch: it frees one entry on the task's branch stack, advances the
 * script pointer past the two-byte opcode, and decrements the current sub-task's if/else nesting
 * level. Returns 1 so the next opcode runs in the same pass.
 */
s32 sceEndIf(void *task) {
    void *pIfLevel;

    M2C_FIELD(task, s32 *, 0x140) = (s32) (M2C_FIELD(task, s32 *, 0x140) - 4);
    M2C_FIELD(task, s32 *, 0x1C) = (s32) (M2C_FIELD(task, s32 *, 0x1C) + 2);
    pIfLevel = task + M2C_FIELD(task, s8 *, 2);
    M2C_FIELD(pIfLevel, u8 *, 4) = (u8) (M2C_FIELD(pIfLevel, u8 *, 4) - 1);
    return 1;
}
