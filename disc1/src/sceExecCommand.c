typedef struct {
    unsigned char pad0[0x1C];
    unsigned char *pCmd;
    unsigned char pad20[0x134];
    void *pWork;
} SceTask;

typedef struct {
    unsigned char pad0[4];
    unsigned char routine;
    unsigned char mode;
    unsigned short pad6;
    unsigned char id;
    unsigned char pad9[0x1C4 - 9];
    unsigned short destX;
    unsigned short destZ;
    unsigned char pad1C8[3];
    unsigned char setFlgNo;
    unsigned short sceFlg;
    unsigned char pad1CE[6];
    unsigned short sceFree0;
    unsigned short sceFree1;
    unsigned short sceFree2;
    unsigned short sceFree3;
} EmWork;

/* One entry of the per-action Subpl tables: animation number plus a padding byte. */
typedef struct {
    unsigned char mot;
    unsigned char pad;
} SubplEnt;

enum {
    DEST_WALK = 4,
    DEST_RUN = 5,
    DEST_BACK = 7,
    DEST_SBACK = 8,
    DEST_TURN = 9,
    PLC_FORWARD_ALT = 0x12,
    SCE_FLG_LOOP_ON = 4
};

extern SubplEnt subplWalk[];
extern SubplEnt subplBack[];
extern SubplEnt subplTurn[];
extern SubplEnt subplSback[];
extern SubplEnt subplRun[];

/**
 * Executes one 8-byte destination command from a task's SCE command stream.
 * Refreshes the work's routine/mode bytes, looks up the animation number for the
 * command mode and enemy id, clears the SCE flags, latches the set-flag number and
 * the destination X/Z, and advances the stream by 8 bytes. Always returns 1.
 */
int sceExecCommand(SceTask *pSce) {
    unsigned char *pCmd;
    EmWork *pEm;
    unsigned int mode;
    unsigned int id;

    pCmd = pSce->pCmd;
    pEm = (EmWork *) pSce->pWork;
    id = pEm->id;
    mode = pCmd[2];
    if (!(pEm->sceFlg & SCE_FLG_LOOP_ON) || pEm->mode != mode) {
        *(unsigned int *) &pEm->routine = (mode << 8) | 4;
    }
    if (id < 0x10) {
        switch (mode) {
        case DEST_WALK:
        case PLC_FORWARD_ALT:
            pEm->sceFree0 = subplWalk[id + 0x10].mot;
            break;
        case DEST_RUN:
            pEm->sceFree0 = subplRun[id + 0x10].mot;
            break;
        case DEST_BACK:
            pEm->sceFree0 = subplBack[id + 0x10].mot;
            break;
        case DEST_SBACK:
            pEm->sceFree0 = subplSback[id + 0x10].mot;
            break;
        case DEST_TURN:
            pEm->sceFree0 = subplTurn[id + 0x10].mot;
            break;
        }
    } else {
        switch (mode) {
        case DEST_WALK:
        case PLC_FORWARD_ALT:
            pEm->sceFree0 = subplWalk[id - 0x40].mot;
            break;
        case DEST_RUN:
            pEm->sceFree0 = subplRun[id - 0x40].mot;
            break;
        case DEST_BACK:
            pEm->sceFree0 = subplBack[id - 0x40].mot;
            break;
        case DEST_SBACK:
            pEm->sceFree0 = subplSback[id - 0x40].mot;
            break;
        case DEST_TURN:
            pEm->sceFree0 = subplTurn[id - 0x40].mot;
            break;
        }
    }
    pEm->setFlgNo = pCmd[3];
    pEm->sceFlg = 0;
    pEm->sceFree1 = 0;
    pEm->destX = *(unsigned short *) (pCmd + 4);
    pEm->destZ = *(unsigned short *) (pCmd + 6);
    pEm->sceFree2 = pEm->destX;
    pEm->sceFree3 = pEm->destZ;
    pSce->pCmd = pCmd + 8;
    return 1;
}
