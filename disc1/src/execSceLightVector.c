typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned short vx;
    unsigned short vy;
    unsigned short vz;
} SVECTOR;

typedef struct {
    unsigned char pad[0x10];
    SVECTOR v[4];
} LIGHT;

typedef struct {
    unsigned char pad[0x2C];
    LIGHT *pLight;
} ROOM;

extern ROOM *gCurrentRoom;
extern short gCutNo;

/**
 * SCD light-vector opcode handler: writes one component (opcode 0xB = vx,
 * 0xC = vy, 0xD = vz) of the pData[2] light source in the current cut's light
 * table from the halfword that follows the opcode, then advances the script
 * pointer past the 6-byte instruction. Always returns 1.
 */
int execSceLightVector(SCE_TASK *pSce) {
    unsigned char *pData;
    SVECTOR *pLightVec;

    pData = pSce->Data;
    pLightVec = &gCurrentRoom->pLight[gCutNo].v[pData[2]];
    switch (pData[3]) {
    case 0xB:
        pLightVec->vx = *(unsigned short *)(pData + 4);
        break;
    case 0xC:
        pLightVec->vy = *(unsigned short *)(pData + 4);
        break;
    case 0xD:
        pLightVec->vz = *(unsigned short *)(pData + 4);
        break;
    }
    pSce->Data = pData + 6;
    return 1;
}
