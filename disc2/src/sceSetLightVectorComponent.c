/* identical to func_800589D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ROOM *gRoomWork;
extern short gViewIndex;

/**
 * SCE command that sets an X/Y/Z component of a room light vector for the current view from script
 * data and advances the script pointer.
 */
int sceSetLightVectorComponent(SCE_TASK *pSce) {
    unsigned char *pData;
    SVECTOR *v;

    pData = pSce->Data;
    v = &gRoomWork->pLight[gViewIndex].v[pData[2]];
    switch (pData[3]) {
    case 0xB:
        v->vx = *(unsigned short *)(pData + 4);
        break;
    case 0xC:
        v->vy = *(unsigned short *)(pData + 4);
        break;
    case 0xD:
        v->vz = *(unsigned short *)(pData + 4);
        break;
    }
    pSce->Data = pData + 6;
    return 1;
}
