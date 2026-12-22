/* identical to func_80058BFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x22];
    short L[3];
} LIGHT;

typedef struct {
    unsigned char pad[0x2C];
    LIGHT *pLight;
} ROOM;

extern ROOM *gRoomWork;

/**
 * SCE script command that sets one component of a room light's L vector. Reads light index, component
 * index, and a 16-bit value from script data, stores it, then advances the script pointer by 6 bytes.
 */
int sceSetLightComponent(SCE_TASK *pSce) {
    unsigned char *data;

    data = pSce->Data;
    gRoomWork->pLight[data[2]].L[data[3]] = *(unsigned short *) (data + 4);
    pSce->Data = data + 6;
    return 1;
}
