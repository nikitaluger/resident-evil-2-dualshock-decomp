s32 biosB0Printf(char *);
s32 biosA0Printf(char *, ...);
s32 func_80085EA0(s32);
s32 func_800861D8(void);
void func_800883A4(void);
s32 CdInterrupt(void);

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
extern char D_80012188[];
extern void (*gCdCallbackSync)(u8, u8 *);
extern void (*gCdCallbackReady)(u8, u8 *);
extern u8 gCdCommand;
extern s32 gCdComstr[];
extern s32 D_800ACE94[];
extern volatile u8 *gCdReg0;
extern volatile Intr_t gCdIntrSyncStatus[];
extern Result_t gCdResultTable[3];
extern Alarm_t D_800C3D58;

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
    ((Alarm_t *)&D_800C3D58)->unk0 = func_80085EA0(-1) + 0x3C0;
    ((Alarm_t *)&D_800C3D58)->unk4 = 0;
    ((Alarm_t *)&D_800C3D58)->unk8 = name;
}

static __inline__ s32 get_alarm(void) {
    if (((Alarm_t *)&D_800C3D58)->unk0 < func_80085EA0(-1) ||
        ((Alarm_t *)&D_800C3D58)->unk4++ > 0x3C0000) {
        biosB0Printf(D_80012100);
        biosA0Printf(D_80012110, ((Alarm_t *)&D_800C3D58)->unk8,
                      gCdComstr[gCdCommand], D_800ACE94[gCdIntrSyncStatus[0].sync],
                      D_800ACE94[gCdIntrSyncStatus[0].ready]);
        func_800883A4();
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
 * Waits for or polls CD-ROM command completion, copying the sync result when a command finishes.
 * In blocking mode it waits until sync completes or an alarm/timeout occurs; in non-blocking mode it returns 0 after one check.
 */
s32 CdSync(s32 mode, char *result) {
    s32 syncStatus;

    set_alarm(D_80012188);

    while (1) {
        if (get_alarm() != 0) {
            return -1;
        }

        if (func_800861D8() != 0) {
            callback();
        }

        syncStatus = gCdIntrSyncStatus[0].sync;

        if (syncStatus == 2 || syncStatus == 5) {
            gCdIntrSyncStatus[0].sync = 2;
            rescpy(result, &gCdResultTable[0], sizeof(Result_t));
            return syncStatus;
        }

        if (mode != 0) {
            break;
        }
    }

    return 0;
}
