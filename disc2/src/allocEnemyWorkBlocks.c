/* identical to allocEnemyWorkBlocks in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gActorCount;
extern char gGpuWork[];
extern char *gWorkAllocPtr;

/**
 * Allocates enemy work blocks from the work allocator for each active actor and stores their pointers
 * in the GPU work enemy table. Clears each block's first word and records the end of the pointer
 * table.
 */
void allocEnemyWorkBlocks(void) {
    u32 blockAddr;
    u32 enemyCount;
    s8 *work = (s8 *)gGpuWork;
    u32 enemyWorkSize = 0x248;
    s32 index;

    enemyCount = gActorCount;
    index = -1;
    blockAddr = (u32)gWorkAllocPtr;
    gWorkAllocPtr = (char *)(blockAddr + enemyCount * enemyWorkSize);

    do {
        *(u32 *)(work + 0x3C30 + (index + 1) * 4) = blockAddr;
        *(s32 *)blockAddr = 0;
        blockAddr += enemyWorkSize;
        index++;
    } while (--enemyCount != 0);

    *(u32 *)(work + 0x214C) = (u32)(work + 0x3C34 + index * 4);
}
