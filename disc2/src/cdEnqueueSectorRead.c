s32 vblankTimer(s32 arg0);
typedef struct {
    u8 b[4];
} U4;

extern s32 cdReadSectorWords;
extern s32 cdReadBuffer;
extern s32 cdReadSectorsLeft;
extern s32 gCdReadAsync;
extern s32 gCdReadSyncCallback;
extern s32 cdReadStartTick;
extern s32 gCdReadStopFlag;

extern void (*cdReadCommandCallback)(void);
extern void (*cdReadSectorDone)(void);

void *cdGetPosInto(s32 arg0);
s32 dsEnqueueCommand(s32 arg0, U4 *arg1, s32 arg2, void *arg3, s32 arg4);
s32 vblankTimer(s32 arg0);
s32 cdSyncIntInstall(void *arg0);

/**
 * Queue a CD read command: set the sector word count, destination buffer and sector
 * count, build a 4-word command word from the address argument (or a default command
 * when the address is NULL), enqueue it on the DSL command stream, record the VBlank
 * start tick, and if async reads are enabled start waiting for completion. Marks a read
 * as in progress and returns the enqueue result.
 */
s32 cdEnqueueSectorRead(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    U4 cmd;
    s32 result;

    if (gCdReadStopFlag == 1) {
        return 0;
    }
    cdReadSectorWords = 0x200;
    cdReadBuffer = arg2;
    cdReadSectorsLeft = arg1;
    if (arg0 == NULL) {
        cmd = *(U4 *)cdGetPosInto(0);
        arg3 |= 0x20;
    } else {
        cmd = *(U4 *)arg0;
        arg3 |= 0x20;
    }
    result = dsEnqueueCommand(arg3 & 0xFF, &cmd, 6, &cdReadCommandCallback, -1);
    cdReadStartTick = vblankTimer(-1);
    if (gCdReadAsync & 1) {
        gCdReadSyncCallback = cdSyncIntInstall(&cdReadSectorDone);
    }
    gCdReadStopFlag = 1;
    return result;
}
