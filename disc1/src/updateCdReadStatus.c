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

s32 cdGetReadStatus(void); /* matched callee */
s32 dsCQEnqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern u8 gCdReadToggle;
extern s8 gCdXaState;
extern u32 gCdStartSector;
extern u32 gCdCurrentSector;
extern u8 gCdTimeoutCount;
extern u8 gCdCommandStatus;

/**
 * Polls CD read completion state, toggles a read flag and retries command 0x11 when ready, and sets
 * the CD status to error when sync/timeout conditions fail.
 */
void updateCdReadStatus(void) {
    u8 toggle;
    u8 timeoutCount;

    if (cdGetReadStatus() == 1) {
        toggle = gCdReadToggle ^ 1;
        gCdReadToggle = toggle;
        if (toggle != 0) {
            do {

            } while (dsCQEnqueue(0x11, 0, 0, -1) == 0);
        }
        if (gCdCommandStatus == 0) {
            gCdXaState = 3;
        }
    }
    if ((u32) gCdCurrentSector < (u32) gCdStartSector) {
        gCdXaState = 3;
    }
    timeoutCount = gCdTimeoutCount + 1;
    gCdTimeoutCount = timeoutCount;
    if ((u32) (timeoutCount & 0xFF) >= 0x3DU) {
        gCdXaState = 3;
    }
}
