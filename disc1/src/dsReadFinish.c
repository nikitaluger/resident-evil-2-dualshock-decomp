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

void dsSetIntrCallback(s32); /* matched callee */
s32 dsCQEnqueue(s32, u8 *, s32, s32); /* extern */
void dsCQInit(void);                            /* extern */
void dsRestoreEventHook(void);                            /* extern */
extern s32 gDsReadMode;
extern s32 gDsReadSyncCallbackPrev;
extern s32 gDsReadBusy;

/**
 * Finishes the current CD data read: resets the command queue and the event
 * hook, restores the CD interrupt callback that dsStartRead saved (mode-1
 * reads only), then queues CD command 9 and clears the read-busy flag.
 */
void dsReadFinish(void) {
    if (gDsReadBusy == 1) {
        dsCQInit();
        dsRestoreEventHook();
        if (gDsReadMode & 1) {
            dsSetIntrCallback(gDsReadSyncCallbackPrev);
        }
        dsCQEnqueue(9, 0, 0, -1);
    }
    gDsReadBusy = 0;
}
