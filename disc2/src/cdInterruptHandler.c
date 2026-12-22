/* identical to cdReadStatus in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 cdPrintError(char *);
s32 biosPrintf(char *, ...);

typedef struct {
    s32 unk0;
    s32 unk4;
} Result_t;

extern char D_8001212C[];
extern char D_80012138[];
extern char D_80012154[];
extern char D_80012168[];
extern s32 D_80012174[];
extern s32 g_cdCmdInt3Ack[];
extern s32 gCdDebugLevel;
extern s32 g_cdLastStatus;
extern s32 g_cdLastResult;
extern s32 g_cdStatEdgeCount;
extern u8 gCdCommand;
extern s32 gCdCommandNames[];
extern s32 g_cdInt3LatchStatus[];
extern volatile u8 gCdIntrStatus[];
extern volatile u8 g_cdStatBlock;
extern volatile u8 g_cdStatCode;
extern volatile u8 *gCdStatusReg;
extern volatile u8 *gCdCommandReg;
extern volatile u8 *gCdParamReg;
extern volatile u8 *gCdReg3;
extern Result_t g_cdResult[3];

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
 * Handles a CD-ROM interrupt, reads response bytes/status into the driver state, and returns the
 * resulting CD event code.
 */
s32 cdInterruptHandler(void) {
    volatile u8 irqType;
    u8 hasError;
    s32 readCount;
    s32 fillIndex;

    volatile char response[8];

    *gCdStatusReg = 1;

    irqType = *gCdReg3 & 0x7;

    if (irqType == 0) {
        return 0;
    }

    hasError = 0;

    while (irqType != (*gCdReg3 & 7)) {
        irqType = *gCdReg3 & 0x7;
    }

    for (readCount = 0; readCount < 8; readCount++) {
        if ((*gCdStatusReg & 0x20) == 0) {
            break;
        }
        response[readCount] = *gCdCommandReg;
    }

    for (fillIndex = readCount; fillIndex < 8; fillIndex++) {
        response[fillIndex] = 0;
    }

    *gCdStatusReg = 1;

    *gCdReg3 = 0x7;

    *gCdParamReg = 0x7;

    if ((irqType != 3) || (g_cdInt3LatchStatus[gCdCommand] != 0)) {
        if ((g_cdLastStatus & 0x10) == 0 && (response[0] & 0x10) != 0) {
            g_cdStatEdgeCount++;
        }

        g_cdLastStatus = response[0];
        g_cdLastResult = response[1];

        hasError = g_cdLastStatus;
        hasError &= (0x1 | 0x4 | 0x8 | 0x10);
    }

    if ((irqType == 5) && (0 < gCdDebugLevel)) {
        biosPrintf(D_8001212C);
        if (gCdDebugLevel > 0) {
            biosPrintf(D_80012138, gCdCommandNames[gCdCommand], g_cdLastStatus, g_cdLastResult);
        }
    }

    switch (irqType) {
    case 3:
        if (hasError) {
            gCdIntrStatus[0] = 5;
            rescpy(&g_cdResult[0], response, sizeof(Result_t));
            return 2;
        }

        if (g_cdCmdInt3Ack[gCdCommand] != 0) {
            gCdIntrStatus[0] = 3;
            rescpy(&g_cdResult[0], response, sizeof(Result_t));
            return 1;
        }

        gCdIntrStatus[0] = 2;
        rescpy(&g_cdResult[0], response, sizeof(Result_t));
        return 2;
    case 2:
        gCdIntrStatus[0] = hasError ? 5 : 2;
        rescpy(&g_cdResult[0], response, sizeof(Result_t));
        return 2;
    case 1:
        if (hasError && readCount == 1) {
            hasError = 0;
        }

        g_cdStatBlock = hasError ? 5 : 1;
        rescpy(&g_cdResult[1], response, sizeof(Result_t));

        *gCdStatusReg = 0;

        *gCdReg3 = 0;
        return 4;
    case 4:
        g_cdStatCode = 4;
        g_cdStatBlock = g_cdStatCode;
        rescpy(&g_cdResult[2], response, sizeof(Result_t));
        rescpy(&g_cdResult[1], response, sizeof(Result_t));
        return 4;
    case 5:
        g_cdStatBlock = 5;
        gCdIntrStatus[0] = g_cdStatBlock;
        rescpy(&g_cdResult[0], response, sizeof(Result_t));
        rescpy(&g_cdResult[1], response, sizeof(Result_t));
        return 6;
    }

    cdPrintError(D_80012154);
    biosPrintf(D_80012168, irqType);
    return 0;
}
