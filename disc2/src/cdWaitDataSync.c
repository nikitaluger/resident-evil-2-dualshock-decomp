/* identical to func_800887B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
s32 cdPrintError(char *);
s32 biosPrintf(char *, ...);
s32 vblankTimer(s32);
s32 func_800861D8(void);
void cdResetIntr(void);
s32 cdReadStatus(void);

typedef struct {
    s32 unk0;
    s32 unk4;
} Result_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    char *unk8;
} Alarm_t;

typedef struct {
    u8 sync;
    u8 ready;
    u8 c;
} Intr_t;

extern char cdTimeoutMsg[];
extern char cdIntrMsgFmt[];
extern char cdDataSyncName[];
extern void (*cdIntrCallbackSync)(u8, u8 *);
extern void (*cdIntrCallbackReady)(u8, u8 *);
extern u8 gCdCommand;
extern s32 gCdCommandNames[];
extern s32 gCdIntrNames[];
extern volatile u8 *gCdDmaChcr;
extern volatile Intr_t gCdIntrStatus[];
extern Result_t gCdResultData[3];
extern Alarm_t gCdAlarm;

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

static __inline__ void cdSetAlarm(char *name) {
    ((Alarm_t *)&gCdAlarm)->unk0 = vblankTimer(-1) + 0x3C0;
    ((Alarm_t *)&gCdAlarm)->unk4 = 0;
    ((Alarm_t *)&gCdAlarm)->unk8 = name;
}

static __inline__ s32 cdAlarmExpired(void) {
    if (((Alarm_t *)&gCdAlarm)->unk0 < vblankTimer(-1) ||
        ((Alarm_t *)&gCdAlarm)->unk4++ > 0x3C0000) {
        cdPrintError(cdTimeoutMsg);
        biosPrintf(cdIntrMsgFmt, ((Alarm_t *)&gCdAlarm)->unk8,
                      gCdCommandNames[gCdCommand], gCdIntrNames[gCdIntrStatus[0].sync],
                      gCdIntrNames[gCdIntrStatus[0].ready]);
        cdResetIntr();
        return -1;
    } else {
        return 0;
    }
}

static __inline__ void cdIntrHandler(void) {
    u8 masked;
    s32 status;

    masked = *gCdDmaChcr & 0x3;
    while ((status = cdReadStatus())) {
        if ((status & 0x4) != 0 && cdIntrCallbackReady) {
            cdIntrCallbackReady(gCdIntrStatus[0].ready, (u8 *)&gCdResultData[1]);
        }
        if ((status & 0x2) != 0 && cdIntrCallbackSync) {
            cdIntrCallbackSync(gCdIntrStatus[0].sync, (u8 *)&gCdResultData[0]);
        }
    }
    *gCdDmaChcr = masked;
}

/* Wait for the CD data-sync status bit with a timeout.
 * Returns 1 when the sync bit is set (if waitForSet is non-zero),
 * 0 when the bit is clear, or -1 if the alarm times out. */
s32 cdWaitDataSync(s32 waitForSet) {
    cdSetAlarm(cdDataSyncName);

    while (1) {
        if (cdAlarmExpired() != 0) {
            return -1;
        }

        if (*(*(volatile u32 * *) &gCdDmaChcr) & 0x1000000) {
            if (waitForSet != 0) {
                return 1;
            }
        } else {
            return 0;
        }
    }

    return 0;
}
