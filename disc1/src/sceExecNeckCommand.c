/* Task wrapper for one SCE command stream entry: pCmd walks the commands,
   pWork is the enemy work block they operate on. */
typedef struct {
    u8 pad0[0x1C];
    u8 *pCmd;
    u8 pad20[0x134];
    SceWorkView *pWork;
} SceCmdTask;

/* Byte view of the neck turn-speed fields at the end of a PARTS_W entry. */
typedef struct {
    u8 pad0[0xA4];
    u8 sceAddDirY;
    u8 sceAddDirZ;
} PartsNeckSpeed;

/* Neck mode bits stored in SceWorkView.neckFlg. */
enum {
    NFLG_DISABLE = 0x01,
    NFLG_LOCK_BODY_YAW = 0x02,
    NFLG_CUSTOM_TARGET = 0x04,
    NFLG_FIXED_ANGLE = 0x08,
    NFLG_FREEZE_PITCH = 0x10,
    NFLG_PITCH_TURN_AWAY = 0x20,
    NFLG_YAW_TURN_AWAY = 0x40,
    NFLG_SCE_SPEED = 0x80
};

/**
 * Executes one 10-byte neck command from the SCE command stream. The mode byte
 * selects which neck aim flags are set (custom target, fixed angle, turn away,
 * ...), the four halfword arguments become the neck target point and turn
 * speed, and mode 5 remaps the target id and marks Y with 0x8000 so the aim
 * code treats X as an enemy index. Advances the stream 10 bytes; returns 1.
 */
s32 sceExecNeckCommand(SceCmdTask *pSce) {
    s32 p3;
    s16 neckX;
    s32 p0;
    s32 p1;
    s32 p2;
    u32 cmdType;
    SceWorkView *pWork;
    PartsNeckSpeed *pNeckSpeed;
    u8 *pCmd;

    pWork = pSce->pWork;
    cmdType = pSce->pCmd[1];
    pWork->neckFlg = NFLG_SCE_SPEED;
    pCmd = pSce->pCmd;
    pNeckSpeed = (PartsNeckSpeed *) ((u8 *) pWork->pSinParts + 0x560);
    p0 = *(s16 *) (pCmd + 2);
    p1 = *(s16 *) (pCmd + 4);
    p2 = *(s16 *) (pCmd + 6);
    p3 = *(s16 *) (pCmd + 8);
    switch (cmdType) {
    case 0:
        pWork->neckFlg |= NFLG_LOCK_BODY_YAW | NFLG_FREEZE_PITCH;
        break;
    case 1:
        pWork->neckFlg |= NFLG_CUSTOM_TARGET;
        break;
    case 2:
        pWork->neckFlg |= NFLG_FIXED_ANGLE;
        break;
    case 3:
        pWork->neckFlg |= NFLG_PITCH_TURN_AWAY | NFLG_FIXED_ANGLE | NFLG_LOCK_BODY_YAW;
        break;
    case 4:
        pWork->neckFlg |= NFLG_YAW_TURN_AWAY | NFLG_FREEZE_PITCH | NFLG_FIXED_ANGLE;
        break;
    case 5:
        pWork->neckFlg |= NFLG_CUSTOM_TARGET;
        break;
    case 6:
        pWork->neckFlg = 0;
        break;
    }
    pWork->neckPointX = (s16) p0;
    pWork->neckPointY = (s16) p1;
    pWork->neckPointZ = (s16) p2;
    if (cmdType == 5) {
        neckX = pWork->neckPointX;
        switch (neckX) {
        case 1:
            pWork->neckPointX = 0;
            break;
        case 2:
            pWork->neckPointX = 1;
            break;
        default:
            pWork->neckPointX = (s16) (*(u16 *) &pWork->neckPointY + 2);
            break;
        }
        pWork->neckPointY = -0x8000;
    }
    pNeckSpeed->sceAddDirY = (u8) p3;
    pNeckSpeed->sceAddDirZ = (u8) ((u32) p3 >> 8);
    pSce->pCmd += 0xA;
    return 1;
}
