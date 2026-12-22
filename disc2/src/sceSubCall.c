/* identical to func_80053924 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Calls an SCE script subroutine: computes the return address from the current instruction, pushes it
 * on the task stack, and increments the current if/else nesting level.
 */
s32 sceSubCall(void *pTask) {
    u8 *pData;
    s8 *pIfelBase;
    u32 returnAddr;
    u32 *pStack;

    pData = M2C_FIELD(pTask, u8 **, 0x1C);
    pIfelBase = (s8 *) pTask + (s8) M2C_FIELD(pTask, s8 *, 2);
    M2C_FIELD(pTask, u8 **, 0x1C) = pData + 4;
    returnAddr = (u32) M2C_FIELD(pTask, u8 **, 0x1C) + M2C_FIELD(pData, u16 *, 2);
    pIfelBase[4] += 1;
    pStack = M2C_FIELD(pTask, u32 **, 0x140);
    M2C_FIELD(pTask, u32 **, 0x140) = pStack + 1;
    *pStack = returnAddr;
    return 1;
}
