/* Steps an SCE object's sub-counter: decrements the counter at offset 2, and while nonzero loads a table pointer and an if-else index from counter-indexed entries, stores them back, computes a jump address, and returns 1; when the counter reaches zero it clears a flag byte and returns 2. */ u32 sceSubCounterStep(u8 *sce) {
    s32 subCounter;
    u8 *tablePtr;
    s32 ifElseIdx;

    subCounter = *(s8 *)(sce + 2);
    if (subCounter != 0) {
        subCounter--;
        tablePtr = *(u8 **)(sce + 0x144 + subCounter * 4);
        ifElseIdx = *(s8 *)((sce + subCounter) + 4);
        *(s8 *)(sce + 2) = subCounter;
        *(u8 **)(sce + 0x1C) = tablePtr;
        *(u8 **)(sce + 0x140) = sce + ((subCounter << 5) + 0xC0) + ((ifElseIdx * 4) + 4);
        return 1;
    }
    sce[1] = 0;
    return 2;
}
