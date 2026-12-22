/* identical to func_800792EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void installSpuDmaIntrHandler(s32); /* matched callee */
s32 spuOpenTransferChannel(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK spuStartTransfer(s32);                         /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern s32 gSpuDmaChannel;
extern s32 gSpuDmaInitialized;
extern M2C_UNK spuWaitDma;

/* One-time SPU DMA transfer init: installs the DMA complete interrupt handler via installSpuDmaIntrHandler, opens a transfer channel with spuOpenTransferChannel, stores the handle in gSpuDmaChannel and starts it with spuStartTransfer. */ void initSpuDmaTransfer(void) {
    s32 channel;

    if (gSpuDmaInitialized == 0) {
        gSpuDmaInitialized = 1;
        EnterCriticalSection();
        installSpuDmaIntrHandler((s32) &spuWaitDma);
        channel = spuOpenTransferChannel(0xF0000009, 0x20, 0x2000, 0);
        gSpuDmaChannel = channel;
        spuStartTransfer(channel);
        ExitCriticalSection();
    }
}
