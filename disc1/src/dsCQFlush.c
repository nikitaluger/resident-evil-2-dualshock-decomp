s32 dsCQPush();
extern u8 gDsQueue[];
extern char gDsQueueEntryCallback[];
extern s32 gDsQueueHead;
extern s32 gDsQueueCurrentSlot;
extern s32 gDsQueueCount;

/**
 * Drains the DS command queue: every pending entry is pushed to the low-level result ring via dsCQPush
 * and its completion callback is collected, then the queue is reset and all entries cleared before the
 * collected callbacks run.
 */
void dsCQFlush(u8 command, s32 param) {
    s32 i;
    s32 j;
    s32 spbuf[8];
    s32 _pad[2];
    s32 (**var_s4)(s32, s32);
    s32 (*temp_v0_2)(s32, s32);
    s32 (*temp_v0_3)(s32, s32);
    char *var_a0;
    char *var_v0;
    s32 entryCommand;
    s32 entryOffset;
    s32 var_a1;
    s32 callbackOffset;
    s32 entryIndex;
    void *var_v0_2;
    char *var_s1;
    s32 (**var_s1_2)(s32, s32);
    s32 headIndex;

    i = 7;
    var_v0 = (char *)&spbuf[7];
    do {
        *(s32 *)var_v0 = 0;
        i -= 1;
        var_v0 -= 4;
    } while (i >= 0);
    headIndex = *(s32 *)(gDsQueue + 0xC0);
    var_a1 = 0;
    entryIndex = headIndex;
    i = 0;
    if (gDsQueueCount > 0) {
        var_s4 = (s32 (**)(s32, s32))&spbuf[0];
        entryOffset = entryIndex * 0x18;
        var_s1 = (char *)(gDsQueue + entryOffset);
        callbackOffset = entryOffset;
        do {
            entryCommand = *(s32 *)var_s1;
            if (entryCommand != var_a1) {
                dsCQPush(entryCommand, command & 0xFF, param);
                temp_v0_2 = (s32 (*)(s32, s32))*(s32 *)(gDsQueueEntryCallback + callbackOffset);
                if (temp_v0_2 != NULL) {
                    *(s32 *)var_s4 = (s32)temp_v0_2;
                }
                var_a1 = *(s32 *)var_s1;
            }
            var_s1 += 0x18;
            entryIndex += 1;
            callbackOffset += 0x18;
            if (entryIndex >= 8) {
                var_s1 = (char *)gDsQueue;
                callbackOffset = 0;
                entryIndex = 0;
            }
            var_s4 += 1;
            i += 1;
        } while (i < gDsQueueCount);
        var_a1 = 0;
    }
    var_a0 = (char *)gDsQueue;
    gDsQueueCount = 0;
    gDsQueueCurrentSlot = 0;
    gDsQueueHead = 0;
    loop_2: {
        j = 3;
        var_v0_2 = var_a0 + 3;
        *(s32 *)var_a0 = 0;
        *(s8 *)(var_a0 + 4) = 0;
        for (; j >= 0; j -= 1) {
            *(s8 *)((char *)var_v0_2 + 5) = 0;
            var_v0_2 = (char *)var_v0_2 - 1;
        }
        *(s32 *)(var_a0 + 0xC) = 0;
        *(s32 *)(var_a0 + 0x10) = 0;
        *(s32 *)(var_a0 + 0x14) = 0;
        var_a0 += 0x18;
        var_a1 += 1;
    } if (var_a1 < 8) { goto loop_2; }
    i = 0;
    var_s1_2 = (s32 (**)(s32, s32))&spbuf[0];
    do {
        temp_v0_3 = *var_s1_2;
        if (temp_v0_3 != NULL) {
            temp_v0_3(command & 0xFF, param);
        }
        i += 1;
        var_s1_2 += 1;
    } while (i < 8);
}
