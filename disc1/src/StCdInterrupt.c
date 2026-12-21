typedef unsigned char u_char;
typedef struct { u_char minute; u_char second; u_char sector; u_char track; } CdlLOC;
typedef struct { u16 id; u16 type; u16 secCount; u16 nSectors; u32 frameCount; u32 frameSize; u16 width; u16 height; u32 dummy1; u32 dummy2; CdlLOC loc; } StHEADER;
#define CdlDiskError 0x05
extern volatile u16 *D_800C3D68;
extern volatile s32 *D_800AD15C;
extern volatile s32 *D_800AD160;
extern volatile s32 *D_800AD16C;
extern volatile s32 *D_800AD17C;
extern s32 D_800AD194;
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
extern s32 D_800DF33C;
extern s32 StRingIdx1;
extern s32 StRingIdx2;
extern s32 StEmu_Addr;
extern u32 StEndFrame;
extern s32 StWaitStartFrame;
extern u16 *D_800EAD98;
extern StHEADER *StRingAddr;
extern s32 StRingSize;
extern volatile u8 *gCdStatusReg;
extern volatile u8 *D_800AD154;
extern volatile u8 *D_800AD158;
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
    if ((StRgb24 != 0) && (*D_800AD16C & 0x01000000)) {
        stCdIntrFlag = 1;
        if (StEmu_Addr != 0) {
            D_800DF33C++;
        }
        D_800AD194 = 1;
        return;
    }
    if (callCdReady(1, result) == CdlDiskError) {
        return;
    }
    subroutine_arg8[1] = result[0];
    subroutine_arg8[2] = result[1];
    if (subroutine_arg8[1] & 4) {
        D_800AD194 = 3;
        return;
    }
    D_800C3D68 = (u16*)&StRingAddr[StRingIdx1];
    if (D_800C3D68[0] != 0) {
        if (StEmu_Addr != 0) {
            D_800DF33C++;
        }
        D_800AD194 = 4;
        return;
    }
    *gCdStatusReg = 0;
    *D_800AD158 = 0;
    *gCdStatusReg = 0;
    *D_800AD158 = 0x80;
    *D_800AD15C = 0x20943;
    *D_800AD160 = 0x1323;
    if (gCdSectorMode == 0) {
        var_v1 = (u8*)&loc;
        do {
            *var_v1++ = *D_800AD154;
        } while (var_v1 < (u8*)(&loc + 1));
        for (skipIdx = 0; skipIdx < 8; skipIdx++) {
            *D_800AD154;
        }
    }
    dmaMode = 0x11000000;
    if (StEmu_Addr != 0) {
        copyWords(D_800C3D68, StEmu_Addr + (D_800DF33C << 0xB), 8, 0);
    } else {
        startDmaTransfer(3, D_800C3D68, 0, 8, dmaMode, 0, 0);
    }
    while (*D_800AD17C & 0x01000000) {
    }
    ((StHEADER*)D_800C3D68)->loc = loc;
    *D_800AD15C = 0x20843;
    *D_800AD160 = 0x1325;
    if ((StWaitStartFrame == 1) && (StStartFrame != 0)) {
        if (StStartFrame != D_800C3D68[4]) {
            D_800C3D68[0] = 0;
            if (StEmu_Addr != 0) {
                D_800DF33C++;
            }
            return;
        }
        StWaitStartFrame = 0;
    }
    if ((D_800C3D68[0] != 0x160) ||
        (((D_800C3D68[1] >> 0xA) & 0x1F) != CChannel)) {
        if (StEmu_Addr != 0) {
            D_800DF33C = 0;
        } else {
            D_800C3D68[0];
        }
        D_800AD194 = 5;
        D_800C3D68[0] = 0;
        return;
    }
    if ((Stsector_offset != D_800C3D68[2]) ||
        ((Stframe_no != 0) && (Stframe_no != D_800C3D68[4]))) {
        Stframe_no = 0;
        Stsector_offset = 0;
        initRingStatus(StRingIdx2, StRingIdx1 - StRingIdx2);
        StRingIdx1 = StRingIdx2;
        D_800C3D68[0] = 0;
        if (StEmu_Addr != 0) {
            D_800DF33C++;
        }
        D_800AD194 = 6;
        return;
    }
    if (D_800C3D68[2] == 0) {
        Stsector_offset = 0;
        Stframe_no = D_800C3D68[4];
        if ((StEndFrame != 0) && (Stframe_no >= StEndFrame)) {
            Stframe_no = 0;
            Stsector_offset = 0;
            initRingStatus(StRingIdx2, StRingIdx1 - StRingIdx2);
            StRingIdx1 = StRingIdx2;
            D_800C3D68[0] = 0;
            StWaitStartFrame = 1;
            if (StFunc2 != NULL) {
                StFunc2();
            }
            if (StEmu_Addr != 0) {
                D_800DF33C++;
            }
            D_800AD194 = 7;
            return;
        }
        if ((u32)(StRingSize - StRingIdx1 - 1) < D_800C3D68[3]) {
            if (StEndFrame == 0) {
                D_800C3D68[0] = 1;
                StWaitStartFrame = 1;
                if (StFunc2 != NULL) {
                    StFunc2();
                }
                if (StEmu_Addr != 0) {
                    D_800DF33C++;
                }
                D_800AD194 = 8;
                return;
            }
            if ((s16)StRingAddr->id != 0) {
                D_800C3D68[0] = 0;
                if (StEmu_Addr != 0) {
                    D_800DF33C++;
                }
                D_800AD194 = 9;
                return;
            }
            D_800C3D68[0] = 1;
            var_a1 = StRingAddr;
            var_a0 = D_800C3D68;
            StRingIdx1 = 0;
            for (copyIdx = 0; copyIdx < 8; copyIdx++) {
                *var_a1++ = *var_a0++;
            }
            D_800C3D68 = StRingAddr;
        }
        StRingIdx2 = StRingIdx1;
    }
    D_800AD194 = 10;
    Stsector_offset++;
    D_800EAD98 = &StRingAddr[StRingSize] + (StRingIdx1 * 0x3F);

    if (StRgb24 != 0) {
        dmaMode = 0x11000000;
        *D_800AD15C = 0x20943;
        *D_800AD160 = 0x1323;
    } else {
        *D_800AD15C = 0x21020843;
        dmaMode = 0x11400100;
    }
    if ((D_800C3D68[3] - 1) == D_800C3D68[2]) {
        StFinalSector = 1;
        if (StEmu_Addr != 0) {
            copyWords(
                D_800EAD98, StEmu_Addr + (D_800DF33C << 0xB) + 0x20, 0x1F8, 1);
            D_800DF33C++;
        } else {
            startDmaTransfer(3, D_800EAD98, 0, 0x1F8, dmaMode, 1, 0);
        }
        Stsector_offset = 0;
        Stframe_no = 0;
        CChannel = StCHANNEL;
    } else {
        if (StEmu_Addr != 0) {
            copyWords(
                D_800EAD98, StEmu_Addr + (D_800DF33C << 0xB) + 0x20, 0x1F8, 0);
            D_800DF33C++;
        } else {
            startDmaTransfer(3, D_800EAD98, 0, 0x1F8, dmaMode, 0, 0);
        }
    }
    *D_800AD160 = 0x1325;
    D_800C3D68[0] = 3;
    StRingIdx1 += 1;
    if ((StEmu_Addr != 0) && (StFinalSector != 0)) {
        cdDataReadyCallback();
    }
}
