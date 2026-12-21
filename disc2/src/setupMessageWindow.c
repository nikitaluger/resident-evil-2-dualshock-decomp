/* identical to func_80039B30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gMessageWork;
extern u16 D_800A26C4;
extern u16 D_800A26C6;

void setupMessageWindow(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s8 *pCom;
    u16 Init_y;

    pCom = (s8 *)gMessageWork;
    M2C_FIELD(pCom, u8 *, 0x30F) = (u8)arg0;
    M2C_FIELD(pCom, u8 *, 0x30E) = (u8)arg3;
    M2C_FIELD(pCom, u16 *, 0x300) = D_800A26C4 + 0x30;
    Init_y = D_800A26C6;
    M2C_FIELD(pCom, u16 *, 0x304) = (u16)arg1;
    M2C_FIELD(pCom, u16 *, 0x306) = (u16)arg2;
    M2C_FIELD(pCom, u8 *, 0x31F) = (u8)arg0;
    M2C_FIELD(pCom, u8 *, 2) = 1;
    M2C_FIELD(pCom, u8 *, 3) = 0;
    M2C_FIELD(pCom, u8 *, 0x2DE) = 0;
    M2C_FIELD(pCom, u16 *, 0x302) = Init_y + 0x8E;
}
