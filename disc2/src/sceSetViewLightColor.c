/* identical to func_80058AD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[4];
    unsigned char Col[8][3];
    unsigned char rest[0xC];
} LIGHT;

typedef struct {
    unsigned char pad[0x2C];
    LIGHT *pLight;
} ROOM;

typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern ROOM *gRoomWork;
extern short gViewIndex;

/**
 * SCE script command: reads a light index, a colour entry index and an RGB triple
 * from the task data, writes the colour into the current view's room light table,
 * then advances the read pointer past the six-byte command.
 */
int sceSetViewLightColor(SCE_TASK *task) {
    unsigned char *data;
    unsigned char (*color)[3];

    data = task->Data;
    color = &gRoomWork->pLight[gViewIndex].Col[data[1]];
    (*color)[0] = data[2];
    (*color)[1] = data[3];
    (*color)[2] = data[4];
    task->Data = data + 6;
    return 1;
}
