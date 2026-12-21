/* identical to updateEspEffectByIdType in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in espSetWorkParamById in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern char gEspWorkArray[];

/* Searches all 96 ESP work slots for entries whose Id and Type match (and optionally whose pMat pointer matches arg4 when non-NULL), then sets each match's Transy (offset 6) and Free3 (offset 0x12) to the given s16 values. Returns void. */ void updateEspEffectByIdType(s32 id, s32 type, s16 transY, s16 free3, void *pMat) {
    u32 slotIdx;
    s8 *esp;

    slotIdx = 0;
    if (pMat != NULL) {
        id &= 0xFF;
        type &= 0xFF;
        for (; slotIdx < 96; slotIdx++) {
            esp = (s8 *)gEspWorkArray + slotIdx * 0x7C;
            if ((*(u8 *)(esp + 0x1C) == id) && (*(u8 *)(esp + 0x1E) == type) && (*(void **)(esp + 0x6C) == pMat)) {
                *(s16 *)(esp + 6) = transY;
                *(s16 *)(esp + 0x12) = free3;
            }
        }
        return;
    }
    id &= 0xFF;
    type &= 0xFF;
    for (; slotIdx < 96; slotIdx++) {
        esp = (s8 *)gEspWorkArray + slotIdx * 0x7C;
        if ((*(u8 *)(esp + 0x1C) == id) && (*(u8 *)(esp + 0x1E) == type)) {
            *(s16 *)(esp + 6) = transY;
            *(s16 *)(esp + 0x12) = free3;
        }
    }
}
