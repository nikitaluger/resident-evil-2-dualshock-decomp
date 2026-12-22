/* identical to func_8007777C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gMemFreePtr[];
extern s32 *gMemBlockTable;

/* Bump-allocator: carves size bytes off gMemFreePtr[0], records {address, size} in gMemBlockTable, returns 0 on success or 1 when the allocation would run past the heap end. */ s32 memAlloc(s32 *outAddr, u32 size) {
    void *freePtr;
    s32 *blockTable;
    s32 nextBlock;

    freePtr = gMemFreePtr[0];
    if ((u32)freePtr + size < 0x801FED00U) {
        blockTable = gMemBlockTable;
        *outAddr = (s32)freePtr;
        blockTable[0] = (s32)freePtr;
        gMemFreePtr[0] = (void *)((u8 *)gMemFreePtr[0] + size);
        gMemBlockTable[1] = size;
        do {
            nextBlock = gMemBlockTable[2];
            gMemBlockTable += 2;
        } while (nextBlock != 0);
        return (s32)gMemBlockTable;
    }
    return 1;
}
