/* SCE task context: command cursor at 0x1C, target work at 0x154. */
typedef struct {
    u8 pad00[0x1C];
    u8 *pCmd;           /* 0x1C */
    u8 pad20[0x134];
    void *pTarget;      /* 0x154 */
} SceColorCommandCtx;

/* One CC part: animation control/count/wait/number, position, draw rect and
 * the model object (pOm) that owns it. */
typedef struct {
    u8 ctrl;
    u8 count;
    u8 wait;
    u8 num;
    u16 posX;
    u16 posY;
    u8 pad8[0x30];
    s16 drawRect[2][4];
    void *pOm;
} CcPart;

/* Color/texture work area: the active parts plus the part count and the
 * current color/texture. */
typedef struct {
    CcPart parts[30];
    u8 pad[2];
    u8 partCount;
    u8 texOld;
} CcWork;

extern CcWork gCcWork;

/**
 * Task handler for a 5-byte CC command: it finds the CcPart owned by the task's
 * target object (pOm), updates that part's animation control, count, wait and
 * number from the command bytes, advances the command cursor and returns 1.
 */
s32 sceExecCcCommand(SceColorCommandCtx *pTask) {
    CcPart *pPart;
    u32 partCount;
    u32 i;
    u8 *pCmd;

    partCount = gCcWork.partCount;
    for (i = 0; i < partCount; i++) {
        pPart = &gCcWork.parts[i];
        if ((void *) pPart->pOm == pTask->pTarget) goto step;
    }
    goto end;
step:
    pCmd = pTask->pCmd;
    pPart->ctrl = pCmd[1] | (pPart->ctrl & 0xC0);
    pPart->count = pCmd[2];
    pPart->wait = pCmd[3];
    pPart->num = pCmd[4];
end:
    pTask->pCmd += 5;
    return 1;
}
