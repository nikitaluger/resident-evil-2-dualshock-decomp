/* identical to func_800587B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80012FB8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80069ADC(u32 arg0, u32 arg1, s32 arg2);
extern u16 D_80098DB0;
extern u8 D_80098DB2;
extern u8 D_800A7A74[];
extern s32 D_800CE2E4[];
extern s32 D_800D52C0;
extern s32 D_800D52CC;
extern s16 D_800D52D4;
extern u8 D_800D52D6;
extern char D_80011544[];

s32 func_80058790(void *pSce) {
    u32 Id;

    Id = M2C_FIELD(M2C_FIELD(pSce, u8 **, 0x1C), u8 *, 1);
    D_800D52D4 = 0xAA;
    D_800D52C0 = 0x3000;
    D_800D52CC = (D_80098DB2 << 0x10) + D_80098DB0 + Id * 6;
    D_800D52D6 = D_800A7A74[Id];
    func_80012FB8(0xAA, D_800CE2E4[0], 2, (s32)D_80011544);
    func_80069ADC(Id, M2C_FIELD(M2C_FIELD(pSce, u8 **, 0x1C), u8 *, 2), D_800CE2E4[0] + 0x21A0);
    M2C_FIELD(pSce, u8 **, 0x1C) = M2C_FIELD(pSce, u8 **, 0x1C) + 3;
    return 1;
}
