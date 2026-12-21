/* identical to func_80054A8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 gSystemFlags[];
s32 startMessage(s32 arg0, u32 arg1, u32 arg2, u32 arg3);

s32 func_80054A64(void *pSce) {
    u8 Mess_no;
    u8 Attr_b;
    u16 Stop_hi;
    u8 *pData;

    pData = M2C_FIELD(pSce, u8 **, 0x1C);
    Mess_no = pData[2];
    Attr_b = pData[3];
    Stop_hi = *(u16 *)(pData + 4);
    M2C_FIELD(pSce, u8 **, 0x1C) = pData + 6;
    startMessage(0, Attr_b | 0x300, (u32)Mess_no, (u32)Stop_hi << 0x10);
    gSystemFlags[0] |= (u32)Stop_hi << 0x10;
    return 1;
}
