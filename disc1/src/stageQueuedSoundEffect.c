typedef struct {
    u8 pad0;
    u8 vol;
    s16 id;
    s16 source;
    s16 ofsX;
    s16 ofsY;
    s16 ofsZ;
} SoundReq;

typedef struct {
    u8 pad[0x1C];
    SoundReq *req;
} SoundQueue;

typedef struct {
    u8 pad[0x38];
    s32 posX;
    s32 posY;
    s32 posZ;
} Emitter;

extern Emitter *pEnemy;
extern Emitter *gEnemy1Ptr;
extern Emitter *pEnemy2[];
extern u8 gRoomObjects[];
s32 stageSoundEffect(s32, s32 *, s32, s32);

/**
 * Stages one queued 3D sound effect. Takes the next request from the queue,
 * resolves the emitter object's world position (enemy 0/1, an enemy slot or a
 * room object), adds the request's offset and calls stageSoundEffect; then
 * advances the queue pointer and returns 1.
 */
s32 stageQueuedSoundEffect(SoundQueue *queue) {
    SoundReq *req;
    s32 a1;
    s32 a2;
    s32 v1;
    s32 pos[3];
    s32 a3;
    s32 a0;

    req = queue->req;
    a1 = req->source;
    a3 = req->vol;
    a0 = req->id;
    a2 = a1 & 0xFF;
    switch (a2) {
    case 0:
        a1 = 0;
        a2 = 0;
        v1 = 0;
        goto after;
    case 1:
        v1 = (s32)pEnemy;
        break;
    case 2:
        v1 = (s32)gEnemy1Ptr;
        break;
    case 3:
        v1 = (s32)pEnemy2[(u32)a1 >> 8];
        break;
    case 4:
        v1 = (s32)(gRoomObjects + ((u32)a1 >> 8) * 504);
        break;
    }
    a1 = *(s32 *)(v1 + 0x38);
    a2 = *(s32 *)(v1 + 0x3C);
    v1 = *(s32 *)(v1 + 0x40);
after:
    pos[0] = req->ofsX + a1;
    pos[1] = req->ofsY + a2;
    pos[2] = req->ofsZ + v1;
    stageSoundEffect((a3 << 24) | ((a0 & 0xFF) << 16) | ((u32)a0 >> 8), pos, a2, a3);
    queue->req = req + 1;
    return 1;
}
