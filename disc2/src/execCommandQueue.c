s32 dsCmdEnqueue();
extern u8 dsCmdQueue[];
extern char g_cmdQueueCallbacks[];
extern s32 dsCmdHead;
extern s32 dsCmdIndex;
extern s32 dsCmdCount;

/** Drains the command queue: for each queued command whose id changed it
 *  forwards the id to the command log and records the entry's callback, then
 *  clears the whole ring and finally invokes the collected callbacks. */
void execCommandQueue(u8 arg0, s32 arg1) {
    s32 n;
    s32 clearCount;
    s32 callbacks[8];
    s32 _pad[2];
    s32 (**ppCallback)(s32, s32);
    s32 (*callbackA)(s32, s32);
    s32 (*callbackB)(s32, s32);
    char *clearEntry;
    char *clearSlot;
    s32 cmdId;
    s32 headOfs;
    s32 tmp;
    s32 entryOfs;
    s32 entryIndex;
    void *clearPos;
    char *entry;
    s32 (**ppCallback2)(s32, s32);
    s32 headIndex;

    n = 7;
    clearSlot = (char *)&callbacks[7];
    do {
        *(s32 *)clearSlot = 0;
        n -= 1;
        clearSlot -= 4;
    } while (n >= 0);
    headIndex = *(s32 *)(dsCmdQueue + 0xC0);
    tmp = 0;
    entryIndex = headIndex;
    n = 0;
    if (dsCmdCount > 0) {
        ppCallback = (s32 (**)(s32, s32))&callbacks[0];
        headOfs = entryIndex * 0x18;
        entry = (char *)(dsCmdQueue + headOfs);
        entryOfs = headOfs;
        do {
            cmdId = *(s32 *)entry;
            if (cmdId != tmp) {
                dsCmdEnqueue(cmdId, arg0 & 0xFF, arg1);
                callbackA = (s32 (*)(s32, s32))*(s32 *)(g_cmdQueueCallbacks + entryOfs);
                if (callbackA != NULL) {
                    *(s32 *)ppCallback = (s32)callbackA;
                }
                tmp = *(s32 *)entry;
            }
            entry += 0x18;
            entryIndex += 1;
            entryOfs += 0x18;
            if (entryIndex >= 8) {
                entry = (char *)dsCmdQueue;
                entryOfs = 0;
                entryIndex = 0;
            }
            ppCallback += 1;
            n += 1;
        } while (n < dsCmdCount);
        tmp = 0;
    }
    clearEntry = (char *)dsCmdQueue;
    dsCmdCount = 0;
    dsCmdIndex = 0;
    dsCmdHead = 0;
    loop_2: {
        clearCount = 3;
        clearPos = clearEntry + 3;
        *(s32 *)clearEntry = 0;
        *(s8 *)(clearEntry + 4) = 0;
        for (; clearCount >= 0; clearCount -= 1) {
            *(s8 *)((char *)clearPos + 5) = 0;
            clearPos = (char *)clearPos - 1;
        }
        *(s32 *)(clearEntry + 0xC) = 0;
        *(s32 *)(clearEntry + 0x10) = 0;
        *(s32 *)(clearEntry + 0x14) = 0;
        clearEntry += 0x18;
        tmp += 1;
    } if (tmp < 8) { goto loop_2; }
    n = 0;
    ppCallback2 = (s32 (**)(s32, s32))&callbacks[0];
    do {
        callbackB = *ppCallback2;
        if (callbackB != NULL) {
            callbackB(arg0 & 0xFF, arg1);
        }
        n += 1;
        ppCallback2 += 1;
    } while (n < 8);
}
