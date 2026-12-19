/* identical to func_80065A0C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80015614(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void *D_800D7600[];
extern u16 D_800DFA90[];

u32 func_800659E4(void *pEm) {
    register u32 Ok_lim;
    register u32 Ng_lim;
    s32 goto_res;
    s8 *pNear;
    u16 *pDist;
    s8 **ppNear;
    s32 idx;
    s8 *pCdirOk;
    s8 *pCdirNg;

    Ok_lim = 0x7FFFFFFF;
    Ng_lim = 0x7FFFFFFF;
    pCdirOk = NULL;
    pCdirNg = NULL;
    idx = 2;
    pDist = D_800DFA90;
    ppNear = (s8 **)D_800D7600;
    do {
        pNear = *ppNear;
        if (pNear != NULL) {
            goto_res = func_80015614(pEm, M2C_FIELD(pNear, s32 *, 0x38), M2C_FIELD(pNear, s32 *, 0x40), 0x400);
            if (goto_res == 0) {
                if (*pDist < Ok_lim) {
                    pCdirOk = pNear;
                }
            } else if (*pDist < Ng_lim) {
                pCdirNg = pNear;
            }
            pDist++;
            ppNear++;
        } else {
            break;
        }
    } while (idx-- != 0);
    if (pCdirOk != NULL) {
        return (u32)pCdirOk;
    }
    return (u32)pCdirNg;
}
