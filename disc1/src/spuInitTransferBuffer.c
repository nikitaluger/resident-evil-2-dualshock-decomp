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

void spuSetDmaCallback(s32); /* matched callee */
s32 func_800956E4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80095724(s32);                         /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern s32 gSpuTransferEvent;
extern s32 gSpuTransferInit;
extern M2C_UNK spuWaitTransferDone;

/**
 * One-time SPU transfer-buffer setup, called from spuReset. When the buffer has not been initialised
 * yet it enters a critical section, installs the transfer-wait callback, allocates a 0x20-byte
 * transfer buffer at address class 0xF0000009, registers the handle and stores it in
 * gSpuTransferEvent.
 */
void spuInitTransferBuffer(void) {
    s32 transferHandle;

    if (gSpuTransferInit == 0) {
        gSpuTransferInit = 1;
        EnterCriticalSection();
        spuSetDmaCallback((s32) &spuWaitTransferDone);
        transferHandle = func_800956E4(0xF0000009, 0x20, 0x2000, 0);
        gSpuTransferEvent = transferHandle;
        func_80095724(transferHandle);
        ExitCriticalSection();
    }
}
