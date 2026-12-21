typedef struct {
    u8 unk0;
    u8 bank;
    s16 seParams;
    s16 targetSel;
    s16 offsetX;
    s16 offsetY;
    s16 offsetZ;
} SeRequest;

typedef struct {
    u8 pad[0x1C];
    SeRequest *pReq;
} SeQueue;

typedef struct {
    u8 pad[0x38];
    s32 posX;
    s32 posY;
    s32 posZ;
} SoundTargetPos;

extern SoundTargetPos *gMotionWork;
extern SoundTargetPos *g_pEnemy;
extern SoundTargetPos *gDefaultTimer[];
extern u8 gObjectModelWork[];
s32 soundEffect(s32, s32 *, s32, s32);

/**
 * Plays the next queued sound effect.  The request's targetSel picks a target
 * work (motion work, enemy, timer or object model) by its low byte and an index
 * by its high byte; that work's position is offset by the request's own offset
 * and the packed bank/SE/3D bits plus position are handed to soundEffect.  The
 * queue pointer advances by one request; always returns 1.
 */
s32 playQueuedSoundEffect(SeQueue *pQueue) {
    SeRequest *pReq;
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 position[3];
    s32 bank;
    s32 seParams;

    pReq = pQueue->pReq;
    posX = pReq->targetSel;
    bank = pReq->bank;
    seParams = pReq->seParams;
    posY = posX & 0xFF;
    switch (posY) {
    case 0:
        posX = 0;
        posY = 0;
        posZ = 0;
        goto after;
    case 1:
        posZ = (s32)gMotionWork;
        break;
    case 2:
        posZ = (s32)g_pEnemy;
        break;
    case 3:
        posZ = (s32)gDefaultTimer[(u32)posX >> 8];
        break;
    case 4:
        posZ = (s32)(gObjectModelWork + ((u32)posX >> 8) * 504);
        break;
    }
    posX = *(s32 *)(posZ + 0x38);
    posY = *(s32 *)(posZ + 0x3C);
    posZ = *(s32 *)(posZ + 0x40);
after:
    position[0] = pReq->offsetX + posX;
    position[1] = pReq->offsetY + posY;
    position[2] = pReq->offsetZ + posZ;
    soundEffect((bank << 24) | ((seParams & 0xFF) << 16) | ((u32)seParams >> 8), position, posY, bank);
    pQueue->pReq = pReq + 1;
    return 1;
}
