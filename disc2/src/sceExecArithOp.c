/* identical to func_8005458C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 execArithOp(u32, s16 *, s32);
extern s16 gSceWorkVar[];

/* Reads a 6-byte SCE-VM arithmetic command (opcode byte, work-variable index byte, s16 immediate), advances the script pointer past it, and applies the operation to the addressed entry of gSceWorkVar. Always returns 1. */ s32 sceExecArithOp(void *pSce) {
    s32 imm;
    u16 cmdWord;
    u8 *pScript;

    pScript = M2C_FIELD(pSce, u8 **, 0x1C);
    cmdWord = M2C_FIELD(pScript, u16 *, 2);
    imm = M2C_FIELD(pScript, s16 *, 4);
    M2C_FIELD(pSce, u8 **, 0x1C) = pScript + 6;
    execArithOp(cmdWord & 0xFF, &gSceWorkVar[cmdWord >> 8], imm);
    return 1;
}
