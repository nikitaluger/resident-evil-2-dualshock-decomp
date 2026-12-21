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

M2C_UNK spuTransferControl();     /* extern */
s32 spuCheckAddressInUse(s32);                             /* extern */
M2C_UNK func_80095704(s32);                         /* extern */
extern s32 spuTransferLock;
extern s32 gSpuAddrShift;
extern volatile s32 gSpuTransferCallback;
extern s32 gSpuTransferEvent;
extern M2C_UNK spuZeroBlock;
extern M2C_UNK revWorkAreaStartTbl;

/**
 * Clears the SPU reverb work area for one reverb mode: validates the mode and its work-area start from
 * revWorkAreaStartTbl, computes the SPU address and byte length, then DMAs a zero block over the range
 * in 0x400-byte chunks. Returns -1 for an invalid mode or an address already in use, otherwise 0.
 */
s32 spuClearReverbWorkArea(u32 reverbMode) {
    volatile s32 savedTransfer;
    s32 savedLock;
    s32 spuAddr;
    s32 moreBlocks;
    s32 lockHeld;
    s32 sizeBelowBlock;
    u32 blockSize;
    u32 transferSize;

    savedTransfer = 0;
    lockHeld = 0;
    if ((reverbMode >= 0xAU) || ((spuCheckAddressInUse(*(s32 *)((s8 *)&revWorkAreaStartTbl + (reverbMode * 4))) != 0))) {
        return -1;
    }
    if (reverbMode == 0) {
        transferSize = 0x10 << gSpuAddrShift;
        spuAddr = 0xFFF0 << gSpuAddrShift;
    } else {
        transferSize = (0x10000 - *(s32 *)((s8 *)&revWorkAreaStartTbl + (reverbMode * 4))) << gSpuAddrShift;
        spuAddr = *(s32 *)((s8 *)&revWorkAreaStartTbl + (reverbMode * 4)) << gSpuAddrShift;
    }
    savedLock = spuTransferLock;
    if (savedLock == 1) {
        spuTransferLock = 0;
        lockHeld = 1;
    }
    moreBlocks = 1;
    if (gSpuTransferCallback != 0) {
        savedTransfer = gSpuTransferCallback;
        gSpuTransferCallback = 0;
    }
    sizeBelowBlock = transferSize < 0x401U;
    do {
        blockSize = transferSize;
        if (sizeBelowBlock == 0) {
            blockSize = 0x400;
        } else {
            moreBlocks = 0;
        }
        spuTransferControl(2, (M2C_UNK *) spuAddr);
        spuTransferControl(1);
        spuTransferControl(3, &spuZeroBlock, blockSize);
        func_80095704(gSpuTransferEvent);
        transferSize -= 0x400;
        spuAddr += 0x400;
        sizeBelowBlock = transferSize < 0x401U;
    } while (moreBlocks != 0);
    if (lockHeld != 0) {
        spuTransferLock = savedLock;
    }
    if (savedTransfer != 0) {
        gSpuTransferCallback = savedTransfer;
    }
    return 0;
}
