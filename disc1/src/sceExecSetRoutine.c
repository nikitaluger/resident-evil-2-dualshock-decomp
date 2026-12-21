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
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits)
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/**
 * SCE script opcode handler that switches an entity's routine: takes the entity work pointer from the
 * task (+0x154), builds the routine number as script[1]<<8|4, clears the entity's 0x1D4/0x1D6
 * counters, stores the routine at +4 and advances the script pointer by 2. Returns 1.
 */
s32 sceExecSetRoutine(void *pTask) {
    u8 *pScript;
    void *pWork;
    u32 routine;

    pWork = M2C_FIELD(pTask, void **, 0x154);
    pScript = M2C_FIELD(pTask, u8 **, 0x1C);
    routine = ((u32) pScript[1] << 8) | 4;
    M2C_FIELD(pWork, u16 *, 0x1D4) = 0;
    M2C_FIELD(pWork, u16 *, 0x1D6) = 0;
    *(u32 *) ((s8 *) pWork + 4) = routine;
    M2C_FIELD(pTask, u8 **, 0x1C) += 2;
    return 1;
}
