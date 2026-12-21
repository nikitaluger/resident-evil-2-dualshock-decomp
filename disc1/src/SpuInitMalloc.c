extern s32 gSpuAddrShift;
extern s32 gSpuMemCount;
extern s32 gSpuAllocLastNum;
extern void *gSpuMemList;

/**
 * Psy-Q libspu SpuInitMalloc: sets up the SPU heap record list over memList with blockCount blocks,
 * writes the first record (free/end marker at the reserved top address and the remaining heap size
 * scaled by the SPU address shift), and returns blockCount, or 0 when no blocks were requested.
 */
s32 SpuInitMalloc(s32 blockCount, void *memList) {
    s32 addrShift;

    if (blockCount > 0) {
        addrShift = gSpuAddrShift;
        *(u32 *)memList = 0x40001010;
        gSpuMemList = memList;
        gSpuAllocLastNum = 0;
        gSpuMemCount = blockCount;
        *(s32 *)((u8 *)memList + 4) = (0x10000 << addrShift) - 0x1010;
        return blockCount;
    }
    return 0;
}
