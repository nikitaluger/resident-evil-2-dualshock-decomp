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
 * SCE task step: advances the task's data pointer by the 16-bit size word stored at data+2, subtracts
 * 4 from the task field at +0x140, decrements the byte counter indexed by the task's sub-index, and
 * returns 1.
 */
s32 sceAdvanceTaskStepByLength(void *task) {
    void *counter;
    void *data;

    data = M2C_FIELD(task, M2C_UNK **, 0x1C);
    M2C_FIELD(task, s32 *, 0x140) = (s32) (M2C_FIELD(task, s32 *, 0x140) - 4);
    M2C_FIELD(task, M2C_UNK **, 0x1C) = (void *) (data + M2C_FIELD(data, u16 *, 2));
    counter = task + M2C_FIELD(task, s8 *, 2);
    M2C_FIELD(counter, u8 *, 4) = (u8) (M2C_FIELD(counter, u8 *, 4) - 1);
    return 1;
}
