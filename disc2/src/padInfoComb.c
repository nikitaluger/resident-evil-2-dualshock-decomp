/* identical to func_80095FBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

extern void *(*gPadWritePort)();

/**
 * Returns pad combination-list info: a negative list index yields the list count,
 * otherwise returns the selected list's length or one of its values.
 */
u8 padInfoComb(s32 port, s32 listIndex, s32 offset) {
    void *padWork;
    void *combEntry;

    padWork = gPadWritePort();
    if (listIndex < 0) {
        return M2C_FIELD(padWork, u8 *, 0xEA);
    }
    if (listIndex < (s32) M2C_FIELD(padWork, u8 *, 0xEA)) {
        combEntry = M2C_FIELD(padWork, s32 *, 8) + (listIndex * 8);
        if (offset < 0) {
            return M2C_FIELD(combEntry, u8 *, 0);
        }
        if (offset < (s32) M2C_FIELD(combEntry, u8 *, 0)) {
            return *(s32 *)(M2C_FIELD(combEntry, s32 *, 4) + offset);
        }
        /* Duplicate return node #8. Try simplifying control flow for better match */
        return 0U;
    }
    return 0U;
}
