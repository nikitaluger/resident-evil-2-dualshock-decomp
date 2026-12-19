/* identical to func_8003A298 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *D_800EA1F4;
void func_8003A5C0(void);
s32 func_8005BA00(u32 arg0, u32 arg1);

u32 func_8003A2B4(u32 arg0, u8 *arg1, u32 *arg2) {
    u8 *pBuf;
    u8 Ret_flg;
    void *pCom = D_800EA1F4;

    if (*arg2 != 0) {
        return 0;
    }
    if (M2C_FIELD(pCom, u8 **, 0x2F8) != arg1) {
        M2C_FIELD(pCom, u8 **, 0x2F8) = arg1;
        M2C_FIELD(pCom, u8 **, 0x2FC) = arg1;
        M2C_FIELD(pCom, u8 *, 0x2D6) = 1;
    }
    if (--M2C_FIELD(pCom, u8 *, 0x2D6) != 0) {
        return 0;
    }
    M2C_FIELD(pCom, u8 *, 0x2D6) = (u8)arg0;
    Ret_flg = 0;
    while (*M2C_FIELD(pCom, u8 **, 0x2FC) != 0) {
        switch (*M2C_FIELD(pCom, u8 **, 0x2FC)) {
        case 0x5D:
            M2C_FIELD(pCom, u8 *, 0) = 0;
            M2C_FIELD(pCom, u8 *, 1)++;
            break;
        case 0x5B:
            M2C_FIELD(pCom, u8 *, 0x2D6) = (*++M2C_FIELD(pCom, u8 **, 0x2FC) - 0x30) * 100;
            M2C_FIELD(pCom, u8 *, 0x2D6) += (*++M2C_FIELD(pCom, u8 **, 0x2FC) - 0x30) * 10;
            M2C_FIELD(pCom, u8 *, 0x2D6) += *++M2C_FIELD(pCom, u8 **, 0x2FC) - 0x30;
            M2C_FIELD(pCom, u8 **, 0x2FC)++;
            return 0;
        case 0x5E:
            M2C_FIELD(pCom, u8 *, 0) -= (*++M2C_FIELD(pCom, u8 **, 0x2FC) - 0x30) * 10 + (*++M2C_FIELD(pCom, u8 **, 0x2FC) - 0x30);
            break;
        case 0x7C:
            M2C_FIELD(pCom, u8 *, 0x2D7) = *++M2C_FIELD(pCom, u8 **, 0x2FC) - 0x30;
            break;
        default:
            Ret_flg = 1;
            pBuf = (u8 *)pCom + 4 + M2C_FIELD(pCom, u8 *, 1) * 0x1E + M2C_FIELD(pCom, u8 *, 0);
            *pBuf = *M2C_FIELD(pCom, u8 **, 0x2FC);
            pBuf = (u8 *)pCom + 0x16C + M2C_FIELD(pCom, u8 *, 1) * 0x1E + M2C_FIELD(pCom, u8 *, 0);
            *pBuf = M2C_FIELD(pCom, u8 *, 0x2D7);
            M2C_FIELD(pCom, s8 *, 0x2D5) = 0x10;
            M2C_FIELD(pCom, u8 *, 0)++;
            break;
        }
        if (M2C_FIELD(pCom, u8 *, 0) > 0x1D) {
            M2C_FIELD(pCom, u8 *, 0) = 0;
            M2C_FIELD(pCom, u8 *, 1)++;
        }
        if (M2C_FIELD(pCom, u8 *, 1) > 0xB) {
            M2C_FIELD(pCom, u8 *, 1)--;
            func_8003A5C0();
        }
        func_8005BA00(0x02100000, 0);
        M2C_FIELD(pCom, u8 **, 0x2FC)++;
        if ((arg0 != 0) && (Ret_flg != 0)) {
            return 0;
        }
    }
    M2C_FIELD(pCom, u8 **, 0x2F8) = NULL;
    *arg2 = 1;
    return 1;
}
