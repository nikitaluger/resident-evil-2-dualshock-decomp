/* identical to func_80058A8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern short gViewIndex;

/**
 * SCE command that sets one L-vector component of the current view's room light from script data, then
 * advances the script pointer by 4 bytes.
 */
int sceSetViewLightComponent(SCE_TASK *task) {
    unsigned char *data;

    data = task->Data;
    gRoomWork->pLight[gViewIndex].L[data[1]] = *(short *) (data + 2);
    task->Data = data + 4;
    return 1;
}
