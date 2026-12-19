/* identical to func_80012FB8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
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

s32 func_8008ABBC();
s32 func_8008AC1C();
s32 func_80031FB0();
s32 func_80085E58();
s32 func_8008A338();
s32 func_8008AB2C();
s32 func_8008BEF4();
s32 func_8008CC30();
s32 func_8008CC44();
extern char D_8009885C[];
extern char D_80098860[];
extern char D_80098862[];
extern char D_80098863[];
extern s32 D_8009A3C8;
extern s32 D_8009A3CC;
extern char D_8009A3E4[];
extern char D_800D52B8[];
extern char D_800D52BC[];
extern u8 D_800D52D7[];
extern s32 func_80013714;
extern s32 func_8001376C;

typedef struct { u8 f0; u8 pad_1[0x2]; s8 f3; u8 pad_4[0x4]; u32 f8; u32 fC; u8 pad_10[0x4]; s32 f14; u16 f18; s16 f1A; s16 f1C; u8 f1E; s8 f1F; s32 f20; u8 pad_24[0x4]; s32 f28; u8 pad_2C[0x4]; u32 * f30; u8 pad_34[0x1]; s8 f35; s8 f36; } PtrRec_pCd;
u32 func_80012FB8(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3) {
    s8 *pCd = (s8 *)D_800D52B8;
    s32 Ret;
    u32 Old_mode;

    Old_mode = arg2;

retry:
    arg2 = Old_mode;

    if (arg2 < 2) {
        ((PtrRec_pCd *) pCd)->f1E = (u8)*(D_80098863 + (arg0 << 3));
        ((PtrRec_pCd *) pCd)->f8 = M2C_FIELD(D_8009885C + (arg0 << 3), u32 *, 0);
        ((PtrRec_pCd *) pCd)->f14 = (M2C_FIELD(D_80098862 + (arg0 << 3), u8 *, 0) << 16) + M2C_FIELD(D_80098860 + (arg0 << 3), u16 *, 0);
    } else {
        arg2 -= 2;
    }

    D_8009A3CC = 0;

    ((PtrRec_pCd *) pCd)->f0 = 1;
    ((PtrRec_pCd *) pCd)->f3 = 1;
    ((PtrRec_pCd *) pCd)->f1C = (s16)arg0;
    ((PtrRec_pCd *) pCd)->f30 = arg1;
    ((PtrRec_pCd *) pCd)->f1A = 0;
    M2C_FIELD(pCd, s32 *, 0x10) = 0;
    ((PtrRec_pCd *) pCd)->f35 = 0;
    ((PtrRec_pCd *) pCd)->f20 = 0;
    ((PtrRec_pCd *) pCd)->f1F = 0;
    ((PtrRec_pCd *) pCd)->f36 = 0;
    ((PtrRec_pCd *) pCd)->f18 = (u16)((((PtrRec_pCd *) pCd)->f8 + 0x7FF) >> 11);
    ((PtrRec_pCd *) pCd)->f28 = ((PtrRec_pCd *) pCd)->f14;
    ((PtrRec_pCd *) pCd)->fC = ((PtrRec_pCd *) pCd)->f8;

    func_8008AB2C();
    func_8008BEF4(((PtrRec_pCd *) pCd)->f28, (s32)D_800D52BC);
    func_8008CC30(&func_80013714);

    do { Ret = func_8008A338(9, 0, 0, -1); } while (Ret == 0);
    do { Ret = func_8008A338(0xE, (s32)(D_8009A3E4 + 1), 0, -1); } while (Ret == 0);
    do { Ret = func_8008A338(0x15, (s32)D_800D52BC, 0, -1); } while (Ret == 0);

    func_8008CC44(&func_8001376C);

    do { Ret = func_8008A338(6, (s32)D_800D52BC, 0, -1); } while (Ret == 0);

    while (1) {
        Ret = func_8008ABBC();

        if (Ret == 1) {
            if ((func_8008AC1C() & 0x20) == 0) {
                ((PtrRec_pCd *) pCd)->f0 = 6;
            } else if (((PtrRec_pCd *) pCd)->fC == 0 && ((PtrRec_pCd *) pCd)->f18 == 0) {
                if (M2C_FIELD(D_800D52D7, u8 *, 0) == M2C_FIELD(D_800D52D7, u8 *, -1) || M2C_FIELD(D_800D52D7, u8 *, -0x1D) == 1) {
                    ((PtrRec_pCd *) pCd)->f0 = 0;
                } else {
                    ((PtrRec_pCd *) pCd)->f0 = 4;
                }
                ((PtrRec_pCd *) pCd)->f35 = 0;
                do { Ret = func_8008A338(9, 0, 0, -1); } while (Ret == 0);
            }
        } else {
            D_8009A3CC++;
            if (D_8009A3CC > 600) {
                D_8009A3C8 = 0;
                ((PtrRec_pCd *) pCd)->f0 = 6;
            }
        }

        if (arg2 != 0) {
            func_80031FB0(1);
        } else {
            func_80085E58(0);
        }

        if (((PtrRec_pCd *) pCd)->f0 > 1) {
            goto retry;
        }

        if (((PtrRec_pCd *) pCd)->f0 == 0) {
            return M2C_FIELD(pCd, u32 *, 0x10);
        }
    }
}
