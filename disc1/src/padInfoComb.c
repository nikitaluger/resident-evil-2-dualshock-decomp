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

extern void *(*getPadPort)();

/**
 * PSY-Q LIBPAD PadInfoComb: reads the pad port state and returns one item of the
 * combined actuator data. With combIndex negative it returns the number of
 * combinations; otherwise it returns the value at dataIndex of that combination,
 * or 0 when either index is out of range.
 */
u8 padInfoComb(s32 port, s32 combIndex, s32 dataIndex) {
    u8 *portState;
    s32 *combEntry;

    portState = getPadPort();
    if (combIndex < 0) {
        return portState[0xEA];
    }
    if (combIndex < (s32)portState[0xEA]) {
        combEntry = (s32 *)(*(s32 *)(portState + 8) + combIndex * 8);
        if (dataIndex < 0) {
            return *(u8 *)combEntry;
        }
        if (dataIndex < (s32)*(u8 *)combEntry) {
            return *(s32 *)(combEntry[1] + dataIndex);
        }
        return 0U;
    }
    return 0U;
}
