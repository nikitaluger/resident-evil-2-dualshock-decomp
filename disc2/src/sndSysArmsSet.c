/* identical to func_80059C74 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void closeVabSlot(s32, s32);
s16 ssVabOpenHeadSticky(s32, s16, s32);
s16 ssVabTransCompleted(s16);
s32 cdReadSectors(u16, s32, s32, void *);
s32 cdReadSectorsToVab(u16, s32, s32, s8, void *);
void buildPlayerModelPackets(void);
void taskSleep(s32);
void spuSetTransferMode(s32);
void releaseVabSlot(s8);
extern s32 D_80011578;
extern s32 D_80011590;
extern u16 gArmsVabHeadSector[];
extern u16 gArmsVabBodySector[];
extern s8 gVabSlotId[];
extern u8 * volatile gVabHeadPtr;
extern s32 gSndCdOn;
extern u8 D_801FA9F8[];

typedef struct {
    u8 pad0[0xC];
    s32 fsize;
    u8 pad10[2];
    u16 ps;
} VabHdr;

/**
 * Loads the ARMS sound bank (VAB) from CD into its SPU VAB slot: closes any open slot, reads the VAB
 * header sector, checks its size, waits for the SPU transfer and opens the bank, then streams the VAB
 * body into it. Retries up to eight times on failure and clears gSndCdOn once the transfer starts.
 */
void sndSysArmsSet(u8 armsType) {
    s16 vabSts;
    u32 readResult;
    s32 headOffset;
    u32 vabBodySize;
    u8 *pBuf;
    VabHdr *pVabHdr;
    s32 retryCount;

    gSndCdOn = 1;
    retryCount = 0;
retry:
    taskSleep(1);
    spuSetTransferMode(0);
    if ((s8) gVabSlotId[0] != -1) {
        releaseVabSlot((s8) gVabSlotId[0]);
        gVabSlotId[0] = -1;
    }
    pBuf = (u8 *) 0x801FAA00;
    headOffset = *(s32 *) (cdReadSectors(gArmsVabHeadSector[armsType], (s32) pBuf, 1, &D_80011578) + 0x801FA9F8);
    gVabHeadPtr = (u8 *) (pBuf + headOffset);
    pVabHdr = (VabHdr *) gVabHeadPtr;
    vabBodySize = pVabHdr->fsize;
    vabBodySize -= 0xA10 + ((u32) pVabHdr->ps << 9);
    vabBodySize &= 0xFFFFFFF0;
    if (36000 < vabBodySize) {
        vabBodySize = 0x96;
        do {
            taskSleep(1);
            vabBodySize--;
        } while (vabBodySize != 0);
        return;
    }
    do {
        taskSleep(1);
        vabSts = ssVabTransCompleted(0);
    } while (vabSts == 0);
    vabSts = ssVabOpenHeadSticky((s32) gVabHeadPtr, 1, 0xB7A0);
    gVabSlotId[0] = (s8) vabSts;
    if ((s32) (s8) gVabSlotId[0] == -1) {
        retryCount++;
        closeVabSlot(1, 0);
        if (retryCount == 8) {
            taskSleep(1);
            return;
        }
        goto retry;
    }
    retryCount = 0;
    readResult = cdReadSectorsToVab(gArmsVabBodySector[armsType], 0, 0x801BFA14, (s8) gVabSlotId[0], &D_80011590);
    if (readResult != 0xFFFFFFFF) {
        buildPlayerModelPackets();
        taskSleep(1);
        gSndCdOn = 0;
        return;
    }
    goto retry;
}
