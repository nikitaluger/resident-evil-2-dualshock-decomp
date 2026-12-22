/* identical to func_80056FF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

/**
 * Toggles the selected SCE work object's word at offset 4 between sentinel 0x1404 and a saved value in
 * the SCE task's 0x170 slot, then advances the script pointer by one byte.
 */
s32 sceExecToggleWorkState(void *pSce) {
    s32 workValue;
    void *pWork;

    pWork = M2C_FIELD(pSce, M2C_UNK **, 0x154);
    workValue = M2C_FIELD(pWork, s32 *, 4);
    if (workValue == 0x1404) {
        M2C_FIELD(pWork, s32 *, 4) = (s32) M2C_FIELD(pSce, s32 *, 0x170);
    } else {
        M2C_FIELD(pSce, s32 *, 0x170) = workValue;
        M2C_FIELD(M2C_FIELD(pSce, M2C_UNK **, 0x154), s32 *, 4) = 0x1404;
    }
    M2C_FIELD(pSce, s32 *, 0x1C) = (s32) (M2C_FIELD(pSce, s32 *, 0x1C) + 1);
    return 1;
}
