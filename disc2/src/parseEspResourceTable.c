/* identical to parseEspResourceTable in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gResSlotId[];
extern s32 *gResDataPtr[];
extern s32 *gResSubPtr[];

/**
 * Parses an ESP resource table entry list into global slot/data/sub-pointer tables and returns the
 * number of entries parsed.
 */
u8 parseEspResourceTable(u8 *slotIds, s32 *offsetPtr, u32 baseAddr, u32 slotBase) {
    u32 header;
    u32 countHi;
    u32 slotId;
    u32 count;
    u32 resAddr;

    count = 0;
    while (count < 8) {
        slotId = gResSlotId[count + slotBase] = slotIds[count];

        if (slotId == 0xFF) {
            break;
        }

        resAddr = *(offsetPtr - count);
        count++;

        resAddr += baseAddr;

        gResDataPtr[slotId] = (s32 *)resAddr;
        header = *(u32 *)resAddr;
        countHi = header >> 16;
        header &= 0xFFFF;
        resAddr += (header * 2 + countHi + 2) * 4;
        gResSubPtr[slotId] = (s32 *)resAddr;
    }

    return count;
}
