s32 spuGcMemoryList();
extern s32 gSpuMemCount;
extern s32 *gSpuMemList;

/**
 * Marks the SPU memory block at addr as free in the SPU memory list, then runs the list garbage
 * collector.
 */
void SpuFree(s32 addr, s32 *initialMemPtr, s32 unused, s32 initialCount) {
char __repair_stack_padding[8];
    char *memPtr;
    s32 blockTag;
    s32 index;
    s32 count;
    s32 memCount;
    s32 endBit;
    s32 freeTag;

    memCount = gSpuMemCount;
    memPtr = initialMemPtr;
    count = initialCount;
    index = 0;
    if (memCount > 0) {
        endBit = 0x40000000;
        freeTag = addr | 0x80000000;
        count = memCount;
        memPtr = gSpuMemList;
loop_2:
        blockTag = *(s32 *)memPtr;
        if (!(blockTag & endBit)) {
            index += 1;
            if (blockTag == addr) {
                *(s32 *)memPtr = freeTag;
            } else {
                memPtr += 8;
                if (index < count) {
                    goto loop_2;
                }
            }
        }
    }
    spuGcMemoryList(addr, memPtr, index, count);
}
