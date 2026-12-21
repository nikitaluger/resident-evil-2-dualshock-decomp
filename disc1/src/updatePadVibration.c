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
 * Ticks the 32 vibration-stack entries (10 bytes each: active flag, power, delay, time, step, current
 * power). Each active entry counts down its delay or time; when the delay has elapsed it advances the
 * power envelope by step and clears the flag if time ran out. Returns the highest motor power seen,
 * used as the DualShock actuator level.
 */
u8 updatePadVibration(u8 *pVibData) {
    s16 step;
    u16 delayLeft;
    u16 timeLeft;
    u16 powCur;
    u32 slotIndex;
    u8 *pEntry;
    u8 power;
    u8 maxPower;
    void *pField;

    pEntry = pVibData;
    maxPower = 0;
    slotIndex = 0;
    pField = pEntry + 1;
    __repair_rows: {
        if (*pEntry != 0) {
            delayLeft = M2C_FIELD(pField, u16 *, 1);
            if (delayLeft != 0) {
                M2C_FIELD(pField, u16 *, 1) = (u16) (delayLeft - 1);
            } else {
                timeLeft = M2C_FIELD(pField, u16 *, 3) - 1;
                M2C_FIELD(pField, u16 *, 3) = timeLeft;
                if (!(timeLeft & 0xFFFF)) {
                    *pEntry = 0;
                }
                step = M2C_FIELD(pField, s16 *, 5);
                if (step != 0) {
                    powCur = M2C_FIELD(pField, u16 *, 7) + step;
                    M2C_FIELD(pField, u16 *, 7) = powCur;
                    M2C_FIELD(pField, u8 *, 0) = (u8) (powCur >> 7);
                }
                power = M2C_FIELD(pField, u8 *, 0);
                if (maxPower < power) {
                    maxPower = power;
                }
            }
        }
        slotIndex += 1;
        pField += 0xA;
        pEntry += 0xA;
    }
if (slotIndex < 0x20U) goto __repair_rows;
    return maxPower;
}
