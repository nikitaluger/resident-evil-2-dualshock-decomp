/* identical to func_80087C34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
s32 cdPrintError(char *);
s32 biosPrintf(char *, ...);
s32 vblankTimer(s32);
s32 cdGetIntrEventFlag(void);
void cdResetIntr(void);
s32 cdInterruptHandler(void);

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
extern char D_80012190[];
extern void (*g_cdSyncCallback)(u8, u8 *);
extern void (*g_cdReadyCallback)(u8, u8 *);
extern u8 gCdCommand;
extern s32 gCdCommandNames[];
extern s32 gCdIntrNames[];
extern volatile u8 *gCdStatusReg;
extern volatile Intr_t gCdIntrStatus[];
extern Result_t g_cdResult[3];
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

static __inline__ void set_alarm(char *name) {
    ((Alarm_t *)&gCdAlarm)->unk0 = vblankTimer(-1) + 0x3C0;
    ((Alarm_t *)&gCdAlarm)->unk4 = 0;
    ((Alarm_t *)&gCdAlarm)->unk8 = name;
}

static __inline__ s32 get_alarm(void) {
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

static __inline__ void callback(void) {
    u8 masked;
    s32 status;

    masked = *gCdStatusReg & 0x3;
    while ((status = cdInterruptHandler())) {
        if ((status & 0x4) != 0 && g_cdReadyCallback) {
            g_cdReadyCallback(gCdIntrStatus[0].ready, (u8 *)&g_cdResult[1]);
        }
        if ((status & 0x2) != 0 && g_cdSyncCallback) {
            g_cdSyncCallback(gCdIntrStatus[0].sync, (u8 *)&g_cdResult[0]);
        }
    }
    *gCdStatusReg = masked;
}

/**
 * Waits for a CD-ROM ready or completion interrupt, optionally copying the result payload.
 * Returns the ready/complete status code, 0 when polling with mode==0, or -1 on timeout.
 */
s32 cdReady(s32 mode, char *result) {
    s32 status;

    set_alarm(D_80012190);

    while (1) {
        if (get_alarm() != 0) {
            return -1;
        }

        if (cdGetIntrEventFlag() != 0) {
            callback();
        }

        status = gCdIntrStatus[0].c;

        if (status != 0) {
            gCdIntrStatus[0].c = 0;
            rescpy(result, &g_cdResult[2], sizeof(Result_t));
            return status;
        }

        status = gCdIntrStatus[0].ready;

        if (status != 0) {
            gCdIntrStatus[0].ready = 0;
            rescpy(result, &g_cdResult[1], sizeof(Result_t));
            return status;
        }

        if (mode != 0) {
            break;
        }
    }

    return 0;
}
