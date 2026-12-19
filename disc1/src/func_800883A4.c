extern s8 *gCdReg0;
extern s8 *gCdReg2;
extern u8 *gCdReg3;
extern volatile s32 *D_800AD0C4;
extern volatile s8 gCdIntrSyncStatus[];
extern volatile u8 gCdIntrReadyStatus;
extern u8 gCdIntrCommandStatus;

void func_800883A4(void) {
    *gCdReg0 = 1;
    if (*gCdReg3 & 7) {
        do {
            *gCdReg0 = 1;
            *gCdReg3 = 7;
            *gCdReg2 = 7;
        } while (*gCdReg3 & 7);
    }
    *(volatile u8 *)&gCdIntrCommandStatus = 0;
    gCdIntrReadyStatus = *(volatile u8 *)&gCdIntrCommandStatus;
    gCdIntrSyncStatus[0] = 2;
    *gCdReg0 = 0;
    *gCdReg3 = 0;
    *D_800AD0C4 = 0x1325;
}
