/* identical to func_8002C94C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 spuOpenTransferChannel(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK spuStartTransfer(s32);                         /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern s32 gCardEventIoE;
extern s32 gCardEventError;
extern s32 gCardEventNew;
extern s32 gCardEventTimeout;
extern s32 sMemCardEvent0;
extern s32 sMemCardEvent1;
extern s32 sMemCardEvent2;

/**
 * Allocates the seven texture display buffer handles under a critical section, then clears each
 * buffer. The handles stay live for the renderer and are released by testCardEvents / testMemCardEvents on
 * teardown.
 */
void allocTexDisplayBuffers(void) {
    EnterCriticalSection();
    gCardEventIoE = spuOpenTransferChannel(0xF4000001, 4, 0x2000, 0);
    gCardEventError = spuOpenTransferChannel(0xF4000001, 0x100, 0x2000, 0);
    gCardEventNew = spuOpenTransferChannel(0xF4000001, 0x2000, 0x2000, 0);
    gCardEventTimeout = spuOpenTransferChannel(0xF4000001, 0x8000, 0x2000, 0);
    sMemCardEvent0 = spuOpenTransferChannel(0xF0000011, 4, 0x2000, 0);
    sMemCardEvent1 = spuOpenTransferChannel(0xF0000011, 0x100, 0x2000, 0);
    sMemCardEvent2 = spuOpenTransferChannel(0xF0000011, 0x8000, 0x2000, 0);
    ExitCriticalSection();
    spuStartTransfer(gCardEventIoE);
    spuStartTransfer(gCardEventError);
    spuStartTransfer(gCardEventNew);
    spuStartTransfer(gCardEventTimeout);
    spuStartTransfer(sMemCardEvent0);
    spuStartTransfer(sMemCardEvent1);
    spuStartTransfer(sMemCardEvent2);
}
