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

M2C_UNK spuTransfer();     /* extern */
s32 spuIsReverbWorkAreaReserved(s32);                             /* extern */
M2C_UNK func_800956BC(s32);                         /* extern */
extern s32 g_spuDmaDirect;
extern s32 gSpuAddrShift;
extern volatile s32 gSpuDmaCallbackAddr;
extern s32 gSpuDmaChannel;
extern M2C_UNK g_spuReverbClearBuf;
extern M2C_UNK g_spuReverbWorkAreaSizes;

/**
 * Clears the reverb work area of the given reverb mode (0..9) by writing zero
 * blocks through the SPU transfer helpers, 0x400 bytes at a time.  Returns -1
 * for an out-of-range mode or an area that is still reserved.  The SPU transfer
 * mode and the pending-transfer word are saved and restored around the clear.
 */
s32 spuClearReverbWorkArea(u32 reverbMode) {
    volatile s32 savedSpuState;
    s32 savedMode;
    s32 spuAddr;
    s32 more;
    s32 restoreMode;
    s32 belowChunk;
    u32 blockSize;
    u32 remaining;

    savedSpuState = 0;
    restoreMode = 0;
    if ((reverbMode >= 0xAU) || ((spuIsReverbWorkAreaReserved(*(s32 *)((s8 *)&g_spuReverbWorkAreaSizes + (reverbMode * 4))) != 0))) {
        return -1;
    }
    if (reverbMode == 0) {
        remaining = 0x10 << gSpuAddrShift;
        spuAddr = 0xFFF0 << gSpuAddrShift;
    } else {
        remaining = (0x10000 - *(s32 *)((s8 *)&g_spuReverbWorkAreaSizes + (reverbMode * 4))) << gSpuAddrShift;
        spuAddr = *(s32 *)((s8 *)&g_spuReverbWorkAreaSizes + (reverbMode * 4)) << gSpuAddrShift;
    }
    savedMode = g_spuDmaDirect;
    if (savedMode == 1) {
        g_spuDmaDirect = 0;
        restoreMode = 1;
    }
    more = 1;
    if (gSpuDmaCallbackAddr != 0) {
        savedSpuState = gSpuDmaCallbackAddr;
        gSpuDmaCallbackAddr = 0;
    }
    belowChunk = remaining < 0x401U;
    do {
        blockSize = remaining;
        if (belowChunk == 0) {
            blockSize = 0x400;
        } else {
            more = 0;
        }
        spuTransfer(2, (M2C_UNK *) spuAddr);
        spuTransfer(1);
        spuTransfer(3, &g_spuReverbClearBuf, blockSize);
        func_800956BC(gSpuDmaChannel);
        remaining -= 0x400;
        spuAddr += 0x400;
        belowChunk = remaining < 0x401U;
    } while (more != 0);
    if (restoreMode != 0) {
        g_spuDmaDirect = savedMode;
    }
    if (savedSpuState != 0) {
        gSpuDmaCallbackAddr = savedSpuState;
    }
    return 0;
}
