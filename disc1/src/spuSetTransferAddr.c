s16 spuSetTransferAddress(s32 arg0, s32 arg1);
extern s16 spuTransferAddr;
extern s32 gSpuAddrShift;

/**
 * Programs the SPU transfer start address: rejects addresses outside the valid SPU RAM window, caches
 * the address reported by spuSetTransferAddress in spuTransferAddr, and returns it converted from SPU
 * address units to bytes with gSpuAddrShift.
 */
s32 spuSetTransferAddr(s32 arg0) {
    s16 addrUnits;

    if ((u32)(arg0 - 0x1010) > 0x7EFE8U) {
        return 0;
    }
    addrUnits = spuSetTransferAddress(-1, arg0);
    spuTransferAddr = addrUnits;
    return (addrUnits & 0xFFFF) << gSpuAddrShift;
}
