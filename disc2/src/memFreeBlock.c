/* identical to func_800777F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct MEMORY_MANAGE {
    void *pAddress;
    u32 Size;
};
extern struct MEMORY_MANAGE sMemBlocks[];
extern struct MEMORY_MANAGE *gMemBlockTable;

/**
 * Frees the tracked memory block whose address is *p by clearing it; returns 1 if not found, 0 if
 * freed. Tracks the lowest-address block in gMemBlockTable.
 */
s32 memFreeBlock(void **p) {
    register struct MEMORY_MANAGE *block;
    s32 earlier;
    s32 notFound;

    block = sMemBlocks;
    while ((block->pAddress != *p) && (block != &sMemBlocks[8])) {
        block++;
    }
    if (block == &sMemBlocks[8]) {
        notFound = 1;
    } else {
        *p = NULL;
        earlier = (block < gMemBlockTable);
        block->pAddress = NULL;
        if (earlier) {
            gMemBlockTable = block;
        }
        notFound = 0;
    }
    return notFound;
}
