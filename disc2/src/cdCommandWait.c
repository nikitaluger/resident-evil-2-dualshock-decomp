/* identical to func_80087F00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
s32 cdPrintError(char *);
s32 biosPrintf(char *, ...);
s32 vblankTimer(s32);
s32 cdGetIntrEventFlag(void);
void cdResetIntr(void);
s32 cdInterruptHandler(void);
s32 cdSyncWait(s32, char *);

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
extern char D_8001219C[];
extern char D_800121A4[];
extern char D_800121B4[];
extern void (*g_cdSyncCallback)(u8, u8 *);
extern void (*g_cdReadyCallback)(u8, u8 *);
extern s32 gCdDebugLevel;
extern u8 gCdMode;
extern u8 gCdCommand;
extern s32 gCdCtrlBlock[];
extern s32 gCdCommandNames[];
extern s32 gCdIntrNames[];
extern s32 gCdCommandParamTable[];
extern volatile u8 *gCdStatusReg;
extern volatile u8 *gCdCommandReg;
extern volatile u8 *gCdParamReg;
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
 * Issues a CD-ROM command and, unless asked not to wait, waits for the drive to finish it.
 *
 * @param com     CD command number
 * @param param   command parameter block (may be null for commands that take none)
 * @param result  receives the drive's result block when the command completes
 * @param noWait  non-zero to return as soon as the command is started
 * @return 0 on success or when not waiting, -1 on timeout, -2 when a
 *         required parameter block is missing
 */
s32 cdCommandWait(u8 com, u8 *param, u8 *result, s32 noWait) {
    s32 i;

    if (!(gCdDebugLevel < 2)) {
        biosPrintf(D_8001219C, gCdCommandNames[com]);
    }

    if ((gCdCommandParamTable[0x40 + com] != 0) && (param == 0)) {
        if (gCdDebugLevel > 0) {
            biosPrintf(D_800121A4, gCdCommandNames[com]);
        }
        return -2;
    }

    cdSyncWait(0, 0);

    if (com == 2) {
        for (i = 0; i < 0x4; ++i) {
            *(u8 *)((u32)&gCdCtrlBlock + i) = param[i];
        }
    }

    if (com == 0xE) {
        gCdMode = *param;
    }

    gCdIntrStatus[0].sync = 0;
    if (gCdCommandParamTable[com] != 0) {
        gCdIntrStatus[0].ready = 0;
    }

    *gCdStatusReg = 0;
    for (i = 0; i < gCdCommandParamTable[0x40 + com]; ++i) {
        *gCdParamReg = param[i];
    }
    gCdCommand = com;
    *gCdCommandReg = gCdCommand;

    if (noWait != 0) {
        return 0;
    }

    set_alarm(D_800121B4);

    while (gCdIntrStatus[0].sync == 0) {
        if (get_alarm() != 0) {
            return -1;
        }

        if (cdGetIntrEventFlag() != 0) {
            callback();
        }
    }

    rescpy(result, &g_cdResult[0], sizeof(Result_t));
    return -!(gCdIntrStatus[0].sync ^ 0x5);
}
