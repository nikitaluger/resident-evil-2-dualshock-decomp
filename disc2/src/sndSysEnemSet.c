/* identical to func_8005A09C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void closeVabSlot();
s16 ssVabOpenHeadSticky();
s16 ssVabTransCompleted();
s32 cdReadSectors();
s32 cdReadSectorsToVab();
s32 buildPlayerModelPackets();
s32 taskSleep();
s32 spuSetTransferMode();
s32 releaseVabSlot();
extern char D_800115A8[];
extern char D_800115C0[];
extern u16 D_80099368;
extern u8 D_8009936A;
extern char gEnemyVabCdTable[];
extern char D_800A7ADC[];
extern char D_800A7ADE[];
extern char D_800A7ADF[];
extern u8 gRoomEnemyVabNo;
extern s8 gRoomEnemyVabSlot[];
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern s16 gCdReadFileNo;
extern u8 gCdReadCheck;
extern s32 D_800D7564;
extern s32 D_800DBB3C;
extern s32 gSndCdOn;
extern s32 gRoomVabSize;
extern u8 D_801F8E08[];

/**
 * Loads the sound bank (VAB) selected by the current sound id: reads the bank's header entry from the
 * sound table, CD-reads it into the sound buffer, loads it into VAB slot 3 and starts its data
 * transfer, retrying up to 8 times on failure. Called during room setup; clears gSndCdOn once the bank
 * is being transferred.
 */
void sndSysEnemSet(void) {
    s32 vabBuf;
    s32 entryOfs;
    s32 retryCount;
    s32 dataOfs;
    s8 vabSlot;
    s32 vabNo;

    gSndCdOn = 1;
    retryCount = 0;
loop_1:
    taskSleep(1);
    spuSetTransferMode(0);
    vabNo = gRoomEnemyVabNo;
    vabBuf = 0x14440;
    vabBuf = gRoomVabSize + vabBuf;
    if (gRoomEnemyVabSlot[0] != -1) {
        releaseVabSlot(gRoomEnemyVabSlot[0]);
        gRoomEnemyVabSlot[0] = -1;
    }
    if (vabNo != 0xFF) {
        entryOfs = vabNo * 0x10;
        D_800DBB3C = 0x801F8E10;
        gCdReadSize = *(s32 *)(gEnemyVabCdTable + entryOfs);
        gCdReadFileNo = 0x161;
        gCdReadPos = D_80099368 + (D_8009936A << 0x10) + (*(u16 *)(D_800A7ADC + entryOfs) + (*(D_800A7ADE + entryOfs) << 0x10));
        gCdReadCheck = *(D_800A7ADF + entryOfs);
        D_800D7564 = *(s32 *)(cdReadSectors(0x161, 0x801F8E10, 3, D_800115A8) + 0x801F8E08) + 0x801F8E10;
        do {
            taskSleep(1);
        } while ((ssVabTransCompleted(0) << 0x10) == 0);
        vabSlot = ssVabOpenHeadSticky(D_800D7564, 3, vabBuf);
        gRoomEnemyVabSlot[0] = vabSlot;
        if (vabSlot == -1) {
            retryCount += 1;
            closeVabSlot(3, 0);
            if (retryCount == 8) {
                taskSleep(1);
                return;
            }
            goto loop_1;
        }
        retryCount = 0;
        dataOfs = (vabNo * 0x10) | 8;
        gCdReadSize = *(s32 *)(gEnemyVabCdTable + dataOfs);
        gCdReadFileNo = 0x161;
        gCdReadPos = D_80099368 + (D_8009936A << 0x10) + (*(u16 *)(D_800A7ADC + dataOfs) + (*(D_800A7ADE + dataOfs) << 0x10));
        gCdReadCheck = *(D_800A7ADF + dataOfs);
        if (cdReadSectorsToVab(0x161, 1, 0x801BFA14, vabSlot, D_800115C0) != -1) {
            buildPlayerModelPackets();
            taskSleep(1);
            gSndCdOn = 0;
        } else {
            goto loop_1;
        }
    }
}
