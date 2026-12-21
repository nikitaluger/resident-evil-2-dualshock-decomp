s32 biosB0Printf(char *);
s32 biosA0Printf(char *, ...);
s32 vsyncService(s32);
s32 getCdDataStatus(void);
void cdReset(void);
s32 CdInterrupt(void);
s32 CdSync(s32, char *);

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

extern char D_80012100[];
extern char D_80012110[];
extern char D_8001219C[];
extern char D_800121A4[];
extern char D_800121B4[];
extern void (*gCdCallbackSync)(u8, u8 *);
extern void (*gCdCallbackReady)(u8, u8 *);
extern s32 gCdDebugLevel;
extern u8 gCdMode;
extern u8 gCdCommand;
extern s32 D_800ACE08[];
extern s32 gCdCommandNames[];
extern s32 gCdStatusNameTable[];
extern s32 D_800ACF34[];
extern volatile u8 *gCdReg0;
extern volatile u8 *gCdReg1;
extern volatile u8 *gCdReg2;
extern volatile Intr_t gCdIntrSyncStatus[];
extern Result_t gCdResultTable[3];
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
    ((Alarm_t *)&gCdAlarm)->unk0 = vsyncService(-1) + 0x3C0;
    ((Alarm_t *)&gCdAlarm)->unk4 = 0;
    ((Alarm_t *)&gCdAlarm)->unk8 = name;
}

static __inline__ s32 get_alarm(void) {
    if (((Alarm_t *)&gCdAlarm)->unk0 < vsyncService(-1) ||
        ((Alarm_t *)&gCdAlarm)->unk4++ > 0x3C0000) {
        biosB0Printf(D_80012100);
        biosA0Printf(D_80012110, ((Alarm_t *)&gCdAlarm)->unk8,
                      gCdCommandNames[gCdCommand], gCdStatusNameTable[gCdIntrSyncStatus[0].sync],
                      gCdStatusNameTable[gCdIntrSyncStatus[0].ready]);
        cdReset();
        return -1;
    } else {
        return 0;
    }
}

static __inline__ void callback(void) {
    u8 masked;
    s32 status;

    masked = *gCdReg0 & 0x3;
    while ((status = CdInterrupt())) {
        if ((status & 0x4) != 0 && gCdCallbackReady) {
            gCdCallbackReady(gCdIntrSyncStatus[0].ready, (u8 *)&gCdResultTable[1]);
        }
        if ((status & 0x2) != 0 && gCdCallbackSync) {
            gCdCallbackSync(gCdIntrSyncStatus[0].sync, (u8 *)&gCdResultTable[0]);
        }
    }
    *gCdReg0 = masked;
}

/**
 * Issues a CD-ROM primitive command with optional parameters and waits for sync unless async mode is
 * requested. Copies the result status on completion and returns success/failure for the command sync
 * state.
 */
s32 cdIssueCommandSync(u8 cmd, u8 *param, u8 *result, s32 async) {
    s32 i;

    if (!(gCdDebugLevel < 2)) {
        biosA0Printf(D_8001219C, gCdCommandNames[cmd]);
    }

    if ((D_800ACF34[0x40 + cmd] != 0) && (param == 0)) {
        if (gCdDebugLevel > 0) {
            biosA0Printf(D_800121A4, gCdCommandNames[cmd]);
        }
        return -2;
    }

    CdSync(0, 0);

    if (cmd == 2) {
        for (i = 0; i < 0x4; ++i) {
            *(u8 *)((u32)&D_800ACE08 + i) = param[i];
        }
    }

    if (cmd == 0xE) {
        gCdMode = *param;
    }

    gCdIntrSyncStatus[0].sync = 0;
    if (D_800ACF34[cmd] != 0) {
        gCdIntrSyncStatus[0].ready = 0;
    }

    *gCdReg0 = 0;
    for (i = 0; i < D_800ACF34[0x40 + cmd]; ++i) {
        *gCdReg2 = param[i];
    }
    gCdCommand = cmd;
    *gCdReg1 = gCdCommand;

    if (async != 0) {
        return 0;
    }

    set_alarm(D_800121B4);

    while (gCdIntrSyncStatus[0].sync == 0) {
        if (get_alarm() != 0) {
            return -1;
        }

        if (getCdDataStatus() != 0) {
            callback();
        }
    }

    rescpy(result, &gCdResultTable[0], sizeof(Result_t));
    return -!(gCdIntrSyncStatus[0].sync ^ 0x5);
}
