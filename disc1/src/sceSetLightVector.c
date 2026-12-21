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

/**
 * SCE command handler that writes one component of a room light's direction vector. The command bytes
 * select the light (pCmd[1]), the vector (pCmd[2]) and the component via opcode pCmd[3] (0xB = vx, 0xC
 * = vy, 0xD = vz), with the u16 value at pCmd+4. Advances the task data pointer by 6 and returns 1.
 */
int sceSetLightVector(SCE_TASK *pSce) {
    unsigned char *pCmd;
    SVECTOR *v;

    pCmd = pSce->Data;
    v = &gCurrentRoom->pLight[pCmd[1]].v[pCmd[2]];
    switch (pCmd[3]) {
    case 0xB:
        v->vx = *(unsigned short *)(pCmd + 4);
        break;
    case 0xC:
        v->vy = *(unsigned short *)(pCmd + 4);
        break;
    case 0xD:
        v->vz = *(unsigned short *)(pCmd + 4);
        break;
    }
    pSce->Data = pCmd + 6;
    return 1;
}
