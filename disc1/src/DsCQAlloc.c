extern s32 gDsQueueHead;
extern s32 gDsQueueCount;
void *DsCQAlloc(void) {
    s32 *count = &gDsQueueCount;
    s32 idx;
    if (*count >= 8) return NULL;
    idx = gDsQueueHead + *count;
    if (idx >= 8) idx -= 8;
    return (void *)((u8 *)&gDsQueueCount - 0xC8 + idx * 0x18);
}
