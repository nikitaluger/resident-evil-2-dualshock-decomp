typedef struct {
    u8 pad[0x1C];
    u8 *pData;
} SceTask;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} ShortVector;

void *sceGetWorkMatrix(s8, s8);
void espSpawnEffectWithId2(u32, s32, void *, ShortVector *);

/**
 * Task handler that consumes one 16-byte effect command from the task's data
 * stream: the record packs the effect id/type, the matrix index, the
 * direction/Id2 word and a short vector. It spawns the ESP effect, advances the
 * stream pointer past the record and returns 1 (command consumed).
 */
s32 sceSpawnEffectTask(SceTask *pSce) {
    u8 *pData;
    u32 idType;
    s32 matNo;
    u32 effectBit;
    ShortVector svec;
    void *pMat;

    pData = pSce->pData;
    idType = *(u16 *) (pData + 2);
    matNo = *(u16 *) (pData + 4);
    pMat = sceGetWorkMatrix(matNo & 0xFF, matNo >> 8);
    matNo = *(u16 *) (pData + 6);
    effectBit = (idType << 24) | ((idType >> 8) << 16) | matNo;
    svec.vx = *(u16 *) (pData + 8);
    svec.vy = *(u16 *) (pData + 10);
    svec.vz = *(u16 *) (pData + 12);
    espSpawnEffectWithId2(effectBit, (*(u16 *) (pData + 14) << 16) | pData[1], pMat, &svec);
    pSce->pData = pData + 16;
    return 1;
}
