/* identical to func_800396FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Advances 32 pad-vibration schedule entries (10 bytes each), ticking delay/time and applying step to
 * the current power level. Returns the highest active power value across all entries.
 */
u8 updatePadVibration(u8 *entries) {
    s16 step;
    u16 delay;
    u16 timeLeft;
    u16 powerCur;
    u32 index;
    u8 *entry;
    u8 power;
    u8 maxPower;
    void *entryData;

    entry = entries;
    maxPower = 0;
    index = 0;
    entryData = entry + 1;
    __repair_rows: {
        if (*entry != 0) {
            delay = M2C_FIELD(entryData, u16 *, 1);
            if (delay != 0) {
                M2C_FIELD(entryData, u16 *, 1) = (u16) (delay - 1);
            } else {
                timeLeft = M2C_FIELD(entryData, u16 *, 3) - 1;
                M2C_FIELD(entryData, u16 *, 3) = timeLeft;
                if (!(timeLeft & 0xFFFF)) {
                    *entry = 0;
                }
                step = M2C_FIELD(entryData, s16 *, 5);
                if (step != 0) {
                    powerCur = M2C_FIELD(entryData, u16 *, 7) + step;
                    M2C_FIELD(entryData, u16 *, 7) = powerCur;
                    M2C_FIELD(entryData, u8 *, 0) = (u8) (powerCur >> 7);
                }
                power = M2C_FIELD(entryData, u8 *, 0);
                if (maxPower < power) {
                    maxPower = power;
                }
            }
        }
        index += 1;
        entryData += 0xA;
        entry += 0xA;
    }
if (index < 0x20U) goto __repair_rows;
    return maxPower;
}
