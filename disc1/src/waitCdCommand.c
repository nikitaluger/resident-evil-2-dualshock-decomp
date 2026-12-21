s32 biosB0Printf(char *);
s32 biosA0Printf(char *, ...);
s32 vsyncService(s32);
s32 getCdDataStatus(void);
void cdReset(void);
s32 CdInterrupt(void);

typedef struct {
    s32 status;
    s32 data;
} CdResult;

typedef struct {
    s32 deadline;
    s32 retryCount;
    char *name;
} CdAlarm;

typedef struct {
    u8 sync;
    u8 ready;
    u8 unk;
} CdIntrStatus;

extern char D_80012100[];
extern char D_80012110[];
extern char D_80012208[];
extern void (*gCdCallbackSync)(u8, u8 *);
extern void (*gCdCallbackReady)(u8, u8 *);
extern u8 gCdCommand;
extern s32 gCdCommandNames[];
extern s32 gCdStatusNameTable[];
extern volatile u8 *gCdReg0;
extern volatile CdIntrStatus gCdIntrSyncStatus[];
extern volatile u32 *gCdRegTable;
extern CdResult gCdResultTable[3];
extern CdAlarm gCdAlarm;

static __inline__ void copyBlock(void *_dst, void *_src, u32 _size) {
    char *pDst = (char *)_dst;
    char *pSrc = (char *)_src;

    if (pDst == 0) {
        return;
    }

    while (_size--) {
        *pDst++ = *pSrc++;
    }
}

static __inline__ void startCdTimeout(char *name) {
    ((CdAlarm *)&gCdAlarm)->deadline = vsyncService(-1) + 0x3C0;
    ((CdAlarm *)&gCdAlarm)->retryCount = 0;
    ((CdAlarm *)&gCdAlarm)->name = name;
}

static __inline__ s32 checkCdTimeout(void) {
    if (((CdAlarm *)&gCdAlarm)->deadline < vsyncService(-1) ||
        ((CdAlarm *)&gCdAlarm)->retryCount++ > 0x3C0000) {
        biosB0Printf(D_80012100);
        biosA0Printf(D_80012110, ((CdAlarm *)&gCdAlarm)->name,
                      gCdCommandNames[gCdCommand], gCdStatusNameTable[gCdIntrSyncStatus[0].sync],
                      gCdStatusNameTable[gCdIntrSyncStatus[0].ready]);
        cdReset();
        return -1;
    } else {
        return 0;
    }
}

static __inline__ void cdInterruptCallback(void) {
    u8 savedReg;
    s32 intrStatus;

    savedReg = *gCdReg0 & 0x3;
    while ((intrStatus = CdInterrupt())) {
        if ((intrStatus & 0x4) != 0 && gCdCallbackReady) {
            gCdCallbackReady(gCdIntrSyncStatus[0].ready, (u8 *)&gCdResultTable[1]);
        }
        if ((intrStatus & 0x2) != 0 && gCdCallbackSync) {
            gCdCallbackSync(gCdIntrSyncStatus[0].sync, (u8 *)&gCdResultTable[0]);
        }
    }
    *gCdReg0 = savedReg;
}

/**
 * Waits for the CD subsystem to finish: starts a timeout alarm, then polls the
 * CD transfer busy bit, aborting (with a BIOS printf of the command and status)
 * when the alarm expires. Returns -1 on timeout, 1 if the bit is still set when
 * reportBusy is nonzero, and 0 once it clears.
 */
s32 waitCdCommand(s32 reportBusy) {
    startCdTimeout(D_80012208);

    while (1) {
        if (checkCdTimeout() != 0) {
            return -1;
        }

        if (*gCdRegTable & 0x1000000) {
            if (reportBusy != 0) {
                return 1;
            }
        } else {
            return 0;
        }
    }

    return 0;
}
