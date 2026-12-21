s32 biosB0Printf(char *);
s32 biosA0Printf(char *, ...);

typedef struct {
    s32 unk0;
    s32 unk4;
} Result_t;

extern char s_cdDiskErrorMsg[];
extern char s_cdDiskErrorDetailFmt[];
extern char s_cdUnknownIntrMsg[];
extern char s_cdUnknownIntrFmt[];
extern s32 D_80012174[];
extern s32 gCdModeTable[];
extern s32 gCdDebugLevel;
extern s32 gCdStatus;
extern s32 gCdStatusCode2;
extern s32 gCdShellOpenCount;
extern u8 gCdCommand;
extern s32 gCdCommandNames[];
extern s32 gCdSyncModeTable[];
extern volatile u8 gCdIntrSyncStatus[];
extern volatile u8 gCdIntrReadyStatus;
extern volatile u8 gCdIntrCommandStatus;
extern volatile u8 *gCdReg0;
extern volatile u8 *gCdReg1;
extern volatile u8 *gCdReg2;
extern volatile u8 *gCdReg3;
extern Result_t gCdResultTable[3];

static __inline__ void rescpy(void *_dst, void *_src, u32 _size) {
    char *pDst = (char *)_dst;
    char *pSrc = (char *)_src;

    if (pDst == 0) {
        return;
    }

    while (_size--) {
        *pDst++ = *pSrc++;
    }
}

/**
 * Handles a CD-ROM BIOS interrupt: reads the interrupt type and response bytes from the CD controller
 * registers, updates CD status/shell-open state, stores the result, and returns a bitmask indicating
 * which sync/ready callbacks are pending.
 */
s32 CdInterrupt(void) {
    volatile u8 intrType;
    u8 hasError;
    s32 readCount;
    s32 padIndex;

    volatile char resultBuf[8];

    *gCdReg0 = 1;

    intrType = *gCdReg3 & 0x7;

    if (intrType == 0) {
        return 0;
    }

    hasError = 0;

    while (intrType != (*gCdReg3 & 7)) {
        intrType = *gCdReg3 & 0x7;
    }

    for (readCount = 0; readCount < 8; readCount++) {
        if ((*gCdReg0 & 0x20) == 0) {
            break;
        }
        resultBuf[readCount] = *gCdReg1;
    }

    for (padIndex = readCount; padIndex < 8; padIndex++) {
        resultBuf[padIndex] = 0;
    }

    *gCdReg0 = 1;

    *gCdReg3 = 0x7;

    *gCdReg2 = 0x7;

    if ((intrType != 3) || (gCdSyncModeTable[gCdCommand] != 0)) {
        if ((gCdStatus & 0x10) == 0 && (resultBuf[0] & 0x10) != 0) {
            gCdShellOpenCount++;
        }

        gCdStatus = resultBuf[0];
        gCdStatusCode2 = resultBuf[1];

        hasError = gCdStatus;
        hasError &= (0x1 | 0x4 | 0x8 | 0x10);
    }

    if ((intrType == 5) && (0 < gCdDebugLevel)) {
        biosA0Printf(s_cdDiskErrorMsg);
        if (gCdDebugLevel > 0) {
            biosA0Printf(s_cdDiskErrorDetailFmt, gCdCommandNames[gCdCommand], gCdStatus, gCdStatusCode2);
        }
    }

    switch (intrType) {
    case 3:
        if (hasError) {
            gCdIntrSyncStatus[0] = 5;
            rescpy(&gCdResultTable[0], resultBuf, sizeof(Result_t));
            return 2;
        }

        if (gCdModeTable[gCdCommand] != 0) {
            gCdIntrSyncStatus[0] = 3;
            rescpy(&gCdResultTable[0], resultBuf, sizeof(Result_t));
            return 1;
        }

        gCdIntrSyncStatus[0] = 2;
        rescpy(&gCdResultTable[0], resultBuf, sizeof(Result_t));
        return 2;
    case 2:
        gCdIntrSyncStatus[0] = hasError ? 5 : 2;
        rescpy(&gCdResultTable[0], resultBuf, sizeof(Result_t));
        return 2;
    case 1:
        if (hasError && readCount == 1) {
            hasError = 0;
        }

        gCdIntrReadyStatus = hasError ? 5 : 1;
        rescpy(&gCdResultTable[1], resultBuf, sizeof(Result_t));

        *gCdReg0 = 0;

        *gCdReg3 = 0;
        return 4;
    case 4:
        gCdIntrCommandStatus = 4;
        gCdIntrReadyStatus = gCdIntrCommandStatus;
        rescpy(&gCdResultTable[2], resultBuf, sizeof(Result_t));
        rescpy(&gCdResultTable[1], resultBuf, sizeof(Result_t));
        return 4;
    case 5:
        gCdIntrReadyStatus = 5;
        gCdIntrSyncStatus[0] = gCdIntrReadyStatus;
        rescpy(&gCdResultTable[0], resultBuf, sizeof(Result_t));
        rescpy(&gCdResultTable[1], resultBuf, sizeof(Result_t));
        return 6;
    }

    biosB0Printf(s_cdUnknownIntrMsg);
    biosA0Printf(s_cdUnknownIntrFmt, intrType);
    return 0;
}
