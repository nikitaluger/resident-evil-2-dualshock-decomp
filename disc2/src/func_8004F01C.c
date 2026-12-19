/* identical to func_8004F044 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8004EC28(void *arg0, s32 arg1, void *arg2);
u32 func_8004C8D8(s8 *pEm, s32 R, s8 *pScd);
extern u16 D_800C3B3E;
extern u16 D_800C3B40;
extern u8 D_800C3B42[];

void func_8004F01C(s8 *pPos, s32 R, s8 *pT_xz) {
    u32 Zone;

    Zone = ((u32)(M2C_FIELD(pPos, s32 *, 0x8C) - (s16)(M2C_FIELD(pT_xz, u16 *, 6) + M2C_FIELD(pT_xz, u16 *, 2) - (M2C_FIELD(pT_xz, u16 *, 4) >> 1))) >> 30) & 2;
    Zone |= (u32)(M2C_FIELD(pPos, s32 *, 0x8C) - (s16)(M2C_FIELD(pT_xz, u16 *, 2) + (M2C_FIELD(pT_xz, u16 *, 4) >> 1))) >> 31;

    switch (Zone) {
    case 0:
        *(u16 *)(D_800C3B42 + 0) = M2C_FIELD(pT_xz, u16 *, 4);
        D_800C3B3E = M2C_FIELD(pT_xz, u16 *, 6) + M2C_FIELD(pT_xz, u16 *, 2) - M2C_FIELD(pT_xz, u16 *, 4);
        D_800C3B40 = M2C_FIELD(pT_xz, u16 *, 4);
        *(u16 *)(D_800C3B42 - 6) = M2C_FIELD(pT_xz, u16 *, 0);
        func_8004EC28(pPos, R, D_800C3B42 - 6);
        return;
    case 2:
        func_8004C8D8(pPos, R, pT_xz);
        return;
    case 3:
        *(u16 *)(D_800C3B42 + 0) = M2C_FIELD(pT_xz, u16 *, 4);
        D_800C3B3E = M2C_FIELD(pT_xz, u16 *, 2);
        D_800C3B40 = M2C_FIELD(pT_xz, u16 *, 4);
        *(u16 *)(D_800C3B42 - 6) = M2C_FIELD(pT_xz, u16 *, 0);
        func_8004EC28(pPos, R, D_800C3B42 - 6);
        return;
    }
}
