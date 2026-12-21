/* identical to func_80058B40 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/* SCE task command: sets one component (vx/vy/vz) of a room light vector from task data bytes 1-5, advances the task data cursor by 6 bytes, and returns 1. */ int setSceLightComponent(SCE_TASK *task) {
    unsigned char *pData;
    SVECTOR *v;

    pData = task->Data;
    v = &gRoomWork->pLight[pData[1]].v[pData[2]];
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
    task->Data = pData + 6;
    return 1;
}
