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

extern ROOM *D_800CE2DC;

int func_80058B18(SCE_TASK *pSce) {
    unsigned char *pData;
    SVECTOR *v;

    pData = pSce->Data;
    v = &D_800CE2DC->pLight[pData[1]].v[pData[2]];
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
