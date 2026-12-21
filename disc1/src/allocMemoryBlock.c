extern void *gFreeMemoryPtr[];
extern s32 *gAllocBlockTable;

/* Memory allocator: allocates size bytes from gFreeMemoryPtr when there is room below 0x801FED00, records (ptr,size) in gAllocBlockTable, advances the free pointer, walks the block table to its end and returns it; returns 1 on failure. */ s32 allocMemoryBlock(s32 *outPtr, u32 size) {
    void *freePtr;
    s32 *blockTable;
    s32 next;

    freePtr = gFreeMemoryPtr[0];
    if ((u32)freePtr + size < 0x801FED00U) {
        blockTable = gAllocBlockTable;
        *outPtr = (s32)freePtr;
        blockTable[0] = (s32)freePtr;
        gFreeMemoryPtr[0] = (void *)((u8 *)gFreeMemoryPtr[0] + size);
        gAllocBlockTable[1] = size;
        do {
            next = gAllocBlockTable[2];
            gAllocBlockTable += 2;
        } while (next != 0);
        return (s32)gAllocBlockTable;
    }
    return 1;
}
