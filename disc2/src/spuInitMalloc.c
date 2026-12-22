/* identical to func_800826BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSpuAddrShift;
extern s32 g_spuMemListBlocks;
extern s32 g_spuAllocLastNum;
extern void *sSpuMemList;

/**
 * Initializes the SPU memory allocator: resets the block bookkeeping and sets up the first free block
 * just past the 0x1010-byte reserved area, sized from the SPU RAM size implied by gSpuAddrShift.
 * Returns the block count, or 0 when none was requested.
 */
s32 spuInitMalloc(s32 numBlocks, void *memList) {
    s32 addrShift;

    if (numBlocks > 0) {
        addrShift = gSpuAddrShift;
        *(u32 *)memList = 0x40001010;
        sSpuMemList = memList;
        g_spuAllocLastNum = 0;
        g_spuMemListBlocks = numBlocks;
        *(s32 *)((u8 *)memList + 4) = (0x10000 << addrShift) - 0x1010;
        return numBlocks;
    }
    return 0;
}
