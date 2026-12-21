extern s32 gSpuAddrShift;
extern SpuMemRecord *gSpuMemList;

/**
 * Checks whether an SPU address falls in an area already allocated from the
 * SPU heap. The address is converted to SPU address units, then the heap
 * record list is walked: free blocks are skipped, the end marker stops the
 * scan, and a used block whose range reaches the address returns 1.
 * Returns 0 when the list is empty or nothing covers the address.
 */
s32 spuCheckAddressInUse(s32 addr) {
    u32 addrUnits;
    u32 blockAddr;
    SpuMemRecord *block;
    u32 freeBlockFlag;
    u32 listEndFlag;
    u32 addrMask;

    addrUnits = addr << gSpuAddrShift;
    if (gSpuMemList == NULL) {
        return 0;
    }
    freeBlockFlag = 0x80000000;
    listEndFlag = 0x40000000;
    addrMask = 0x0FFFFFFF;
    block = gSpuMemList;
    for (;;) {
        blockAddr = block->addr;
        if (blockAddr & freeBlockFlag) {
            block++;
            continue;
        }
        if (blockAddr & listEndFlag) {
            break;
        }
        blockAddr &= addrMask;
        if (blockAddr >= addrUnits) {
            return 1;
        }
        if (addrUnits < blockAddr + block->size) {
            return 1;
        }
        block++;
    }
    return 0;
}
