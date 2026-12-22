/* identical to func_80058C4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[4];
    unsigned char Col[8][3];
    unsigned char rest[0xC];
} LIGHT;

typedef struct {
    unsigned char pad[0x2C];
    LIGHT *pLight;
} ROOM;

extern ROOM *gRoomWork;

/**
 * Sets an RGB entry in a room light's color table from SCE script data, then advances the script pointer.
 */
int sceSetLightColor(SCE_TASK *task) {
    unsigned char *data;
    unsigned char (*color)[3];

    data = task->Data;
    color = &gRoomWork->pLight[data[1]].Col[data[2]];
    (*color)[0] = data[3];
    (*color)[1] = data[4];
    (*color)[2] = data[5];
    task->Data = data + 6;
    return 1;
}
