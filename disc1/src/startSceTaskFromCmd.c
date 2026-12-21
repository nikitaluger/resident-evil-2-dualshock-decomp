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

M2C_UNK startSceTask(u16, u8);                     /* extern */
extern s32 gStopFlags;

/**
 * Starts a scene task from a command record: the task level is the halfword at +0 and the event number
 * the byte at +3. The request is ignored while gStopFlags marks the game as stopping, and the handler
 * always returns 0.
 */
s32 startSceTaskFromCmd(void *pCmd) {
    if (!(gStopFlags & 0x02000000)) {
        startSceTask(M2C_FIELD(pCmd, u16 *, 0), M2C_FIELD(pCmd, u8 *, 3));
    }
    return 0;
}
