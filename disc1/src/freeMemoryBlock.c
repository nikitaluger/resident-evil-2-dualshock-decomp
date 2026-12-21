struct MEMORY_MANAGE {
    void *pAddress;
    u32 Size;
};
extern struct MEMORY_MANAGE gMemoryBlockTable[];
extern struct MEMORY_MANAGE *gAllocBlockTable;

/**
 * Frees a tracked memory block: scans gMemoryBlockTable for the entry whose address equals *ppAddr,
 * clears it and lowers gAllocBlockTable if the freed slot is below it. Returns 0 when the block
 * was freed, or 1 when the address is not in the table.
 */
s32 freeMemoryBlock(void **ppAddr) {
    register struct MEMORY_MANAGE *pBlock;
    s32 wasBelow;
    s32 result;

    pBlock = gMemoryBlockTable;
    while ((pBlock->pAddress != *ppAddr) && (pBlock != &gMemoryBlockTable[8])) {
        pBlock++;
    }
    if (pBlock == &gMemoryBlockTable[8]) {
        result = 1;
    } else {
        *ppAddr = NULL;
        wasBelow = (pBlock < gAllocBlockTable);
        pBlock->pAddress = NULL;
        if (wasBelow) {
            gAllocBlockTable = pBlock;
        }
        result = 0;
    }
    return result;
}
