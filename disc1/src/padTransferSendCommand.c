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

M2C_UNK func_80096A24(void *, u8);                  /* extern */
extern M2C_UNK (*gPadTransferCallback)(s32);
extern M2C_UNK (*pPadTransferDoneCallback)();
extern M2C_UNK (*pPadTransferCleanupCallback)();
extern s32 gPadTransferCompletionFlag;
extern s32 gPadPortIndex;
extern s32 gPadPortIndexLimit;
extern s32 gPadTransferStatus;

/**
 * PAD transfer state handler: flushes pending transfer state when complete, optionally writes two
 * command buffers via the transfer callback, then sends the pad command byte (0x42 by default, or the
 * byte at work+0x36).
 */
void padTransferSendCommand(void *work) {

    if ((gPadPortIndex == gPadPortIndexLimit) && (gPadTransferCompletionFlag != 0)) {
        pPadTransferCleanupCallback();
        pPadTransferDoneCallback();
    }
    if (gPadTransferStatus != 0) {
        gPadTransferCallback(M2C_FIELD(work, s32 *, 0xC));
        gPadTransferCallback(M2C_FIELD(work, s32 *, 0xC) + 0xF0);
    }
    if (M2C_FIELD(work, u8 *, 0x36) == 0) {
        func_80096A24(work, 0x42);
    } else {
        func_80096A24(work, M2C_FIELD(work, u8 *, 0x36));
    }
}
