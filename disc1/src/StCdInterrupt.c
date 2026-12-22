typedef unsigned char u_char;
typedef struct { u_char minute; u_char second; u_char sector; u_char track; } CdlLOC;
typedef struct { u16 id; u16 type; u16 secCount; u16 nSectors; u32 frameCount; u32 frameSize; u16 width; u16 height; u32 dummy1; u32 dummy2; CdlLOC loc; } StHEADER;
#define CdlDiskError 0x05
extern volatile u16 *gStRingPtr;
extern volatile s32 *gCdromDelayReg;
extern volatile s32 *gComDelayReg;
extern volatile s32 *gStDmaRegPtrs;
extern volatile s32 *gStCdDmaRegPtrs;
extern s32 StCdIntrStatus;
extern s32 Stframe_no;
extern s16 Stsector_offset;
extern s32 StRgb24;
extern s32 gCdSectorMode;
extern void (*StFunc2)(void);
extern s32 stCdIntrFlag;
extern s32 StCHANNEL;
extern s32 StStartFrame;
extern s32 CChannel;
extern s32 StFinalSector;
extern s32 StEmu_Idx;
extern s32 StRingIdx1;
extern s32 StRingIdx2;
extern s32 StEmu_Addr;
extern u32 StEndFrame;
extern s32 StWaitStartFrame;
extern u16 *StPayloadAddr;
extern StHEADER *StRingAddr;
extern s32 StRingSize;
extern volatile u8 *gCdStatusReg;
extern volatile u8 *gCdStatusReg2;
extern volatile u8 *gCdRequestReg;
extern volatile s32 *gDmaControl;
extern volatile u8 *gDmaInterrupt;
extern s32 callCdReady(s32, void *);
extern int initRingStatus(s32, u32);
extern void copyWords(s32*, void*, u32, u32);
extern void startDmaTransfer(s32, void*, u32, u32, u32, u_char, u32);
extern void cdDataReadyCallback(void);
/**
 * Handles CD-ROM streaming interrupts: reads sector headers into the ST ring buffer, validates
 * frame/sector/channel sequencing, and kicks DMA (or emulated copy) for sector payloads.
 */
void StCdInterrupt(void) {
    volatile s16 subroutine_arg8[4];
    CdlLOC loc;
    u_char result[8];
    u32* var_a1;
    s32 dmaMode;
    u32* var_a0;
    u32 skipIdx;
    u32 copyIdx;
    u8* var_v1;

    if (StFinalSector == 1) {
        return;
    }
    if ((StRgb24 != 0) && (*gStDmaRegPtrs & 0x01000000)) {
        stCdIntrFlag = 1;
        if (StEmu_Addr != 0) {
            StEmu_Idx++;
        }
        StCdIntrStatus = 1;
        return;
    }
    if (callCdReady(1, result) == CdlDiskError) {
        return;
    }
    subroutine_arg8[1] = result[0];
    subroutine_arg8[2] = result[1];
    if (subroutine_arg8[1] & 4) {
        StCdIntrStatus = 3;
        return;
    }
    gStRingPtr = (u16*)&StRingAddr[StRingIdx1];
    if (gStRingPtr[0] != 0) {
        if (StEmu_Addr != 0) {
            StEmu_Idx++;
        }
        StCdIntrStatus = 4;
        return;
    }
    *gCdStatusReg = 0;
    *gCdRequestReg = 0;
    *gCdStatusReg = 0;
    *gCdRequestReg = 0x80;
    *gCdromDelayReg = 0x20943;
    *gComDelayReg = 0x1323;
    if (gCdSectorMode == 0) {
        var_v1 = (u8*)&loc;
        do {
            *var_v1++ = *gCdStatusReg2;
        } while (var_v1 < (u8*)(&loc + 1));
        for (skipIdx = 0; skipIdx < 8; skipIdx++) {
            *gCdStatusReg2;
        }
    }
    dmaMode = 0x11000000;
    if (StEmu_Addr != 0) {
        copyWords(gStRingPtr, StEmu_Addr + (StEmu_Idx << 0xB), 8, 0);
    } else {
        startDmaTransfer(3, gStRingPtr, 0, 8, dmaMode, 0, 0);
    }
    while (*gStCdDmaRegPtrs & 0x01000000) {
    }
    ((StHEADER*)gStRingPtr)->loc = loc;
    *gCdromDelayReg = 0x20843;
    *gComDelayReg = 0x1325;
    if ((StWaitStartFrame == 1) && (StStartFrame != 0)) {
        if (StStartFrame != gStRingPtr[4]) {
            gStRingPtr[0] = 0;
            if (StEmu_Addr != 0) {
                StEmu_Idx++;
            }
            return;
        }
        StWaitStartFrame = 0;
    }
    if ((gStRingPtr[0] != 0x160) ||
        (((gStRingPtr[1] >> 0xA) & 0x1F) != CChannel)) {
        if (StEmu_Addr != 0) {
            StEmu_Idx = 0;
        } else {
            gStRingPtr[0];
        }
        StCdIntrStatus = 5;
        gStRingPtr[0] = 0;
        return;
    }
    if ((Stsector_offset != gStRingPtr[2]) ||
        ((Stframe_no != 0) && (Stframe_no != gStRingPtr[4]))) {
        Stframe_no = 0;
        Stsector_offset = 0;
        initRingStatus(StRingIdx2, StRingIdx1 - StRingIdx2);
        StRingIdx1 = StRingIdx2;
        gStRingPtr[0] = 0;
        if (StEmu_Addr != 0) {
            StEmu_Idx++;
        }
        StCdIntrStatus = 6;
        return;
    }
    if (gStRingPtr[2] == 0) {
        Stsector_offset = 0;
        Stframe_no = gStRingPtr[4];
        if ((StEndFrame != 0) && (Stframe_no >= StEndFrame)) {
            Stframe_no = 0;
            Stsector_offset = 0;
            initRingStatus(StRingIdx2, StRingIdx1 - StRingIdx2);
            StRingIdx1 = StRingIdx2;
            gStRingPtr[0] = 0;
            StWaitStartFrame = 1;
            if (StFunc2 != NULL) {
                StFunc2();
            }
            if (StEmu_Addr != 0) {
                StEmu_Idx++;
            }
            StCdIntrStatus = 7;
            return;
        }
        if ((u32)(StRingSize - StRingIdx1 - 1) < gStRingPtr[3]) {
            if (StEndFrame == 0) {
                gStRingPtr[0] = 1;
                StWaitStartFrame = 1;
                if (StFunc2 != NULL) {
                    StFunc2();
                }
                if (StEmu_Addr != 0) {
                    StEmu_Idx++;
                }
                StCdIntrStatus = 8;
                return;
            }
            if ((s16)StRingAddr->id != 0) {
                gStRingPtr[0] = 0;
                if (StEmu_Addr != 0) {
                    StEmu_Idx++;
                }
                StCdIntrStatus = 9;
                return;
            }
            gStRingPtr[0] = 1;
            var_a1 = StRingAddr;
            var_a0 = gStRingPtr;
            StRingIdx1 = 0;
            for (copyIdx = 0; copyIdx < 8; copyIdx++) {
                *var_a1++ = *var_a0++;
            }
            gStRingPtr = StRingAddr;
        }
        StRingIdx2 = StRingIdx1;
    }
    StCdIntrStatus = 10;
    Stsector_offset++;
    StPayloadAddr = &StRingAddr[StRingSize] + (StRingIdx1 * 0x3F);

    if (StRgb24 != 0) {
        dmaMode = 0x11000000;
        *gCdromDelayReg = 0x20943;
        *gComDelayReg = 0x1323;
    } else {
        *gCdromDelayReg = 0x21020843;
        dmaMode = 0x11400100;
    }
    if ((gStRingPtr[3] - 1) == gStRingPtr[2]) {
        StFinalSector = 1;
        if (StEmu_Addr != 0) {
            copyWords(
                StPayloadAddr, StEmu_Addr + (StEmu_Idx << 0xB) + 0x20, 0x1F8, 1);
            StEmu_Idx++;
        } else {
            startDmaTransfer(3, StPayloadAddr, 0, 0x1F8, dmaMode, 1, 0);
        }
        Stsector_offset = 0;
        Stframe_no = 0;
        CChannel = StCHANNEL;
    } else {
        if (StEmu_Addr != 0) {
            copyWords(
                StPayloadAddr, StEmu_Addr + (StEmu_Idx << 0xB) + 0x20, 0x1F8, 0);
            StEmu_Idx++;
        } else {
            startDmaTransfer(3, StPayloadAddr, 0, 0x1F8, dmaMode, 0, 0);
        }
    }
    *gComDelayReg = 0x1325;
    gStRingPtr[0] = 3;
    StRingIdx1 += 1;
    if ((StEmu_Addr != 0) && (StFinalSector != 0)) {
        cdDataReadyCallback();
    }
}
