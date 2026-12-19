/* identical to func_800505FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
int func_80050F58(void *pSca_dat);
s32 func_80050FA0(void *arg0);
u32 func_8005042C(s32 *arg0);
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

s32 func_8005042C(void *arg0);
s32 func_80050F58(void *arg0);
s32 func_80050FA0(void *arg0);
u16 func_80050734(s32 X, s32 Z, s32 Sx, s32 Sz, s32 Sw, s32 Sd, s32 *pX, s32 *pZ);

typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SVECTOR;

void func_800505D4(s8 *pPos, s8 *pSca_dat, s8 *pSuper, s8 *pVec) {
    SVECTOR Unused_vec = { 0, -100, 0, 0 };
    s32 Bx;
    s32 Bz;
    s32 Bw;
    s32 Bd;
    s32 Hi;
    s32 Span;

    (void)Unused_vec;
    Bx = M2C_FIELD(pSca_dat, s16 *, 0);
    Hi = func_80050F58(pSca_dat);
    Bz = M2C_FIELD(pSca_dat, s16 *, 2);
    Bw = M2C_FIELD(pSca_dat, u16 *, 4);
    Span = func_80050FA0(pSca_dat) - Hi;
    Bd = M2C_FIELD(pSca_dat, u16 *, 6);

    switch ((u32)(func_8005042C(pSuper))) {
    case 0:
        func_80050734(M2C_FIELD(pPos, s32 *, 0), M2C_FIELD(pPos, s32 *, 8), Bx, Bz, Bw, Bd, (s32 *)(pVec + 0), (s32 *)(pVec + 8));
        break;
    case 1:
        func_80050734(M2C_FIELD(pPos, s32 *, 4), M2C_FIELD(pPos, s32 *, 8), Hi, Bz, Span, Bd, (s32 *)(pVec + 4), (s32 *)(pVec + 8));
        break;
    case 2:
        func_80050734(M2C_FIELD(pPos, s32 *, 0), M2C_FIELD(pPos, s32 *, 4), Bx, Hi, Bw, Span, (s32 *)(pVec + 0), (s32 *)(pVec + 4));
        break;
    }
}
