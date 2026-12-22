/* identical to func_80084F44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 spuGcMemList();
extern s32 g_spuMemListBlocks;
extern s32 *sSpuMemList;

/* Frees an SPU memory block: marks the list entry as free, counts scanned entries, then delegates to spuGcMemList to merge and sort the list. */ void spuFreeAddr(s32 addr, s32 *pMemList, s32 size, s32 count) {
char __repair_stack_padding[8];
    char *pEntry;
    s32 entry;
    s32 foundIndex;
    s32 listEnd;
    s32 listLen;
    s32 freeMark;
    s32 freeKey;

    listLen = g_spuMemListBlocks;
    pEntry = pMemList;
    listEnd = count;
    foundIndex = 0;
    if (listLen > 0) {
        freeMark = 0x40000000;
        freeKey = addr | 0x80000000;
        listEnd = listLen;
        pEntry = sSpuMemList;
loop_2:
        entry = *(s32 *)pEntry;
        if (!(entry & freeMark)) {
            foundIndex += 1;
            if (entry == addr) {
                *(s32 *)pEntry = freeKey;
            } else {
                pEntry += 8;
                if (foundIndex < listEnd) {
                    goto loop_2;
                }
            }
        }
    }
    spuGcMemList(addr, pEntry, foundIndex, listEnd);
}
