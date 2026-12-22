/* identical to func_80088E64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char u_char;
typedef struct { u_char minute; u_char second; u_char sector; u_char track; } CdlLOC;
typedef struct { u16 id; u16 type; u16 secCount; u16 nSectors; u32 frameCount; u32 frameSize; u16 width; u16 height; u32 dummy1; u32 dummy2; CdlLOC loc; } StHEADER;
#define CdlDiskError 0x05
extern volatile u16 *gMovieCurSlotHeader;
extern volatile s32 *g_pCdromDelay;
extern volatile s32 *g_pCdComDelay;
extern volatile s32 *g_pMdecInChcr;
extern volatile s32 *g_pCdDmaChcr;
extern s32 gMovieReadState;
extern s32 gMovieBusyFlag;
extern s16 gMovieFrameFlag;
extern s32 gMovieLoopFlag;
extern s32 gMovieBcdUpdateBlocked;
extern void (*gMovieUserParam)(void);
extern s32 gMovieReadPending;
extern s32 gMovieState;
extern s32 gMovieChannel;
extern s32 gMovieTimer;
extern s32 gMoviePlaying;
extern s32 gMovieFrameIndex;
extern s32 gMoviePlayingSlot;
extern s32 gMoviePrevSlot;
extern s32 gMovieFrameBuffer;
extern u32 gMovieReleaseFlag;
extern s32 gMovieActiveFlag;
extern u16 *gMovieFrameDest;
extern StHEADER *gMovieSlotStatus;
extern s32 gMovieFrameBaseSlot;
extern volatile u8 *g_pCdStatus;
extern volatile u8 *g_pCdParamReg;
extern volatile u8 *g_pCdReg3;
extern volatile s32 *D_800AD164;
extern volatile u8 *dsCmdNeedsSetloc;
extern s32 waitCdReady(s32, void *);
extern int clearMovieSlotStatus(s32, u32);
extern void copyWords(s32*, void*, u32, u32);
extern void dmaTransfer(s32, void*, u32, u32, u32, u_char, u32);
extern void movieSlotFinished(void);
/**
 * Reads and validates the next sector of the current movie (FMV) slot from the CD: it fetches the
 * 32-byte STR header via DMA, checks the magic, frame rate and frame/sector counters, retimes CD-ROM
 * access, then DMAs the frame data to the MDEC. Each outcome is recorded in gMovieReadState and the
 * slot/frame counters are advanced, or rolled back when the header is stale.
 */
void readMovieFrame(void) {
    volatile s16 subroutine_arg8[4];
    CdlLOC loc;
    u_char result[8];
    u32* slotSrc;
    s32 dmaChcr;
    u32* slotDst;
    u32 i;
    u32 n;
    u8* pByte;

    if (gMoviePlaying == 1) {
        return;
    }
    if ((gMovieLoopFlag != 0) && (*g_pMdecInChcr & 0x01000000)) {
        gMovieReadPending = 1;
        if (gMovieFrameBuffer != 0) {
            gMovieFrameIndex++;
        }
        gMovieReadState = 1;
        return;
    }
    if (waitCdReady(1, result) == CdlDiskError) {
        return;
    }
    subroutine_arg8[1] = result[0];
    subroutine_arg8[2] = result[1];
    if (subroutine_arg8[1] & 4) {
        gMovieReadState = 3;
        return;
    }
    gMovieCurSlotHeader = (u16*)&gMovieSlotStatus[gMoviePlayingSlot];
    if (gMovieCurSlotHeader[0] != 0) {
        if (gMovieFrameBuffer != 0) {
            gMovieFrameIndex++;
        }
        gMovieReadState = 4;
        return;
    }
    *g_pCdStatus = 0;
    *g_pCdReg3 = 0;
    *g_pCdStatus = 0;
    *g_pCdReg3 = 0x80;
    *g_pCdromDelay = 0x20943;
    *g_pCdComDelay = 0x1323;
    if (gMovieBcdUpdateBlocked == 0) {
        pByte = (u8*)&loc;
        do {
            *pByte++ = *g_pCdParamReg;
        } while (pByte < (u8*)(&loc + 1));
        for (i = 0; i < 8; i++) {
            *g_pCdParamReg;
        }
    }
    dmaChcr = 0x11000000;
    if (gMovieFrameBuffer != 0) {
        copyWords(gMovieCurSlotHeader, gMovieFrameBuffer + (gMovieFrameIndex << 0xB), 8, 0);
    } else {
        dmaTransfer(3, gMovieCurSlotHeader, 0, 8, dmaChcr, 0, 0);
    }
    while (*g_pCdDmaChcr & 0x01000000) {
    }
    ((StHEADER*)gMovieCurSlotHeader)->loc = loc;
    *g_pCdromDelay = 0x20843;
    *g_pCdComDelay = 0x1325;
    if ((gMovieActiveFlag == 1) && (gMovieChannel != 0)) {
        if (gMovieChannel != gMovieCurSlotHeader[4]) {
            gMovieCurSlotHeader[0] = 0;
            if (gMovieFrameBuffer != 0) {
                gMovieFrameIndex++;
            }
            return;
        }
        gMovieActiveFlag = 0;
    }
    if ((gMovieCurSlotHeader[0] != 0x160) ||
        (((gMovieCurSlotHeader[1] >> 0xA) & 0x1F) != gMovieTimer)) {
        if (gMovieFrameBuffer != 0) {
            gMovieFrameIndex = 0;
        } else {
            gMovieCurSlotHeader[0];
        }
        gMovieReadState = 5;
        gMovieCurSlotHeader[0] = 0;
        return;
    }
    if ((gMovieFrameFlag != gMovieCurSlotHeader[2]) ||
        ((gMovieBusyFlag != 0) && (gMovieBusyFlag != gMovieCurSlotHeader[4]))) {
        gMovieBusyFlag = 0;
        gMovieFrameFlag = 0;
        clearMovieSlotStatus(gMoviePrevSlot, gMoviePlayingSlot - gMoviePrevSlot);
        gMoviePlayingSlot = gMoviePrevSlot;
        gMovieCurSlotHeader[0] = 0;
        if (gMovieFrameBuffer != 0) {
            gMovieFrameIndex++;
        }
        gMovieReadState = 6;
        return;
    }
    if (gMovieCurSlotHeader[2] == 0) {
        gMovieFrameFlag = 0;
        gMovieBusyFlag = gMovieCurSlotHeader[4];
        if ((gMovieReleaseFlag != 0) && (gMovieBusyFlag >= gMovieReleaseFlag)) {
            gMovieBusyFlag = 0;
            gMovieFrameFlag = 0;
            clearMovieSlotStatus(gMoviePrevSlot, gMoviePlayingSlot - gMoviePrevSlot);
            gMoviePlayingSlot = gMoviePrevSlot;
            gMovieCurSlotHeader[0] = 0;
            gMovieActiveFlag = 1;
            if (gMovieUserParam != NULL) {
                gMovieUserParam();
            }
            if (gMovieFrameBuffer != 0) {
                gMovieFrameIndex++;
            }
            gMovieReadState = 7;
            return;
        }
        if ((u32)(gMovieFrameBaseSlot - gMoviePlayingSlot - 1) < gMovieCurSlotHeader[3]) {
            if (gMovieReleaseFlag == 0) {
                gMovieCurSlotHeader[0] = 1;
                gMovieActiveFlag = 1;
                if (gMovieUserParam != NULL) {
                    gMovieUserParam();
                }
                if (gMovieFrameBuffer != 0) {
                    gMovieFrameIndex++;
                }
                gMovieReadState = 8;
                return;
            }
            if ((s16)gMovieSlotStatus->id != 0) {
                gMovieCurSlotHeader[0] = 0;
                if (gMovieFrameBuffer != 0) {
                    gMovieFrameIndex++;
                }
                gMovieReadState = 9;
                return;
            }
            gMovieCurSlotHeader[0] = 1;
            slotSrc = gMovieSlotStatus;
            slotDst = gMovieCurSlotHeader;
            gMoviePlayingSlot = 0;
            for (n = 0; n < 8; n++) {
                *slotSrc++ = *slotDst++;
            }
            gMovieCurSlotHeader = gMovieSlotStatus;
        }
        gMoviePrevSlot = gMoviePlayingSlot;
    }
    gMovieReadState = 10;
    gMovieFrameFlag++;
    gMovieFrameDest = &gMovieSlotStatus[gMovieFrameBaseSlot] + (gMoviePlayingSlot * 0x3F);

    if (gMovieLoopFlag != 0) {
        dmaChcr = 0x11000000;
        *g_pCdromDelay = 0x20943;
        *g_pCdComDelay = 0x1323;
    } else {
        *g_pCdromDelay = 0x21020843;
        dmaChcr = 0x11400100;
    }
    if ((gMovieCurSlotHeader[3] - 1) == gMovieCurSlotHeader[2]) {
        gMoviePlaying = 1;
        if (gMovieFrameBuffer != 0) {
            copyWords(
                gMovieFrameDest, gMovieFrameBuffer + (gMovieFrameIndex << 0xB) + 0x20, 0x1F8, 1);
            gMovieFrameIndex++;
        } else {
            dmaTransfer(3, gMovieFrameDest, 0, 0x1F8, dmaChcr, 1, 0);
        }
        gMovieFrameFlag = 0;
        gMovieBusyFlag = 0;
        gMovieTimer = gMovieState;
    } else {
        if (gMovieFrameBuffer != 0) {
            copyWords(
                gMovieFrameDest, gMovieFrameBuffer + (gMovieFrameIndex << 0xB) + 0x20, 0x1F8, 0);
            gMovieFrameIndex++;
        } else {
            dmaTransfer(3, gMovieFrameDest, 0, 0x1F8, dmaChcr, 0, 0);
        }
    }
    *g_pCdComDelay = 0x1325;
    gMovieCurSlotHeader[0] = 3;
    gMoviePlayingSlot += 1;
    if ((gMovieFrameBuffer != 0) && (gMoviePlaying != 0)) {
        movieSlotFinished();
    }
}
