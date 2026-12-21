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

s32 getDsQueueCount(void); /* matched callee */
M2C_UNK vsyncService(M2C_UNK);                     /* extern */
extern u8 gCdXaState;

/**
 * XA start-up state (Cd.Status == 1): each call waits one vsync and, when the sound-driver command
 * queue is empty, moves the status to 2 (XA running) and returns. Called from the CD status dispatcher
 * until the status leaves 1.
 */
void updateCdXaStart(void) {
    do {
        vsyncService(0);
        if (getDsQueueCount() == 0) {
            gCdXaState = 2;
        }
    } while (gCdXaState != 2);
}
