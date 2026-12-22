s16 spuEncodeAddress(s32 arg0, s32 arg1);
extern s16 g_spuMemAddr;
extern s32 gSpuAddrShift;

/**
 * Sets the SPU transfer start address. Validates the byte address is within
 * SPU RAM range, encodes it, stores the encoded address, and returns the
 * shifted SPU address, or 0 if the address is out of range.
 */
s32 spuSetSpuAddr(s32 spuAddr) {
    s16 encodedAddr;

    if ((u32)(spuAddr - 0x1010) > 0x7EFE8U) {
        return 0;
    }
    encodedAddr = spuEncodeAddress(-1, spuAddr);
    g_spuMemAddr = encodedAddr;
    return (encodedAddr & 0xFFFF) << gSpuAddrShift;
}
