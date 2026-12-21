/* identical to espResourceInit in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u32 cdReadSectors(s32 arg0, s32 arg1, s32 arg2, void *arg3);
u8 parseEspResourceTable(u8 *arg0, s32 *arg1, u32 arg2, u32 arg3);
extern u8 gResSlotId[];
extern s32 *gResDataPtr[];
extern s32 *gResSubPtr[];
extern char gEspWorkArray[];
extern s32 g_coreEspFilename;

/* Initialises ESP resources: clears the ESP work array, resets the resource slot/data/sub tables, loads CORE00.ESP from CD and parses its resource table. */ u8 espResourceInit(void) {
    u32 n;
    s32 *coreEnd;
    s32 slotCnt;
    s32 off;

    slotCnt = 0x60;
    off = 0x2E80;
    do {
        off -= 0x7C;
        slotCnt -= 1;
        *(u16 *)((s8 *)&gEspWorkArray[0x18] + off) = 0;
    } while (slotCnt != 0);

    n = 16;
    while (n) {
        n--;
        gResSlotId[n] = 0xFF;
    }

    n = 64;
    while (n) {
        n--;
        gResDataPtr[n] = (s32 *)-1;
        gResSubPtr[n] = (s32 *)-1;
    }

    n = cdReadSectors(0x90, 0x801FC400, 1, &g_coreEspFilename);

    coreEnd = (s32 *)0x801FC400;
    coreEnd += n >> 2;
    if (n & 3) {
        coreEnd++;
    }

    parseEspResourceTable((u8 *)0x801FC400, coreEnd - 1, 0x801FC400, 0);
}
