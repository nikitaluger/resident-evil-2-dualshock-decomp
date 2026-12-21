/**
 * Computes the work-buffer size for an owner's parts array: for each 0xAC-byte part record it adds 12
 * bytes plus 20 bytes per element of one sub-array and 26 bytes per element of another, using the
 * element counts stored at +0x14 of the structs the part points to at +8 and +0x10.
 */
s32 calcPartsWorkSize(u8 *pPartsOwner) {
    s32 workSize = 0;
    s32 partCount = *(u8 *)(pPartsOwner + 0x107);
    u8 *pPart = *(u8 **)(pPartsOwner + 0x198);

    while (partCount--) {
        workSize += 12;
        workSize += *(s32 *)(*(u8 **)(pPart + 8) + 0x14) * 20;
        workSize += *(s32 *)(*(u8 **)(pPart + 0x10) + 0x14) * 26;
        pPart += 0xAC;
    }
    return workSize;
}
