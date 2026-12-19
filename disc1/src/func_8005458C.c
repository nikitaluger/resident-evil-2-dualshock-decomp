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

s32 func_80054634(u32, s16 *, s32);
extern s16 D_800D47EC[];

s32 func_8005458C(void *pSce) {
    s32 Imm;
    u16 Cmd_word;
    u8 *pData;

    pData = M2C_FIELD(pSce, u8 **, 0x1C);
    Cmd_word = M2C_FIELD(pData, u16 *, 2);
    Imm = M2C_FIELD(pData, s16 *, 4);
    M2C_FIELD(pSce, u8 **, 0x1C) = pData + 6;
    func_80054634(Cmd_word & 0xFF, &D_800D47EC[Cmd_word >> 8], Imm);
    return 1;
}
