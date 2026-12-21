/* identical to func_800566F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

void *getWorkMatrix(signed char, signed char);
void espSpawnEffectDirY(unsigned int, short, void *, SVECTOR *, SVECTOR *);

/* SCE task command: spawns an ESP effect at a given Y direction from task-data arguments (packed effect id/type, matrix work-kind, hotspot and direction), then advances the task data cursor by 22 bytes and returns success. */ int sceSpawnEffectDirY(SCE_TASK *task) {
    unsigned char *data;
    unsigned int idType;
    int workKind;
    unsigned int effectKey;
    void *matrix;
    SVECTOR hot;
    SVECTOR dirVec;

    data = task->Data;
    idType = *(unsigned short *) (data + 2);
    workKind = (short) ((unsigned short *) data)[2];
    matrix = getWorkMatrix((signed char) workKind, workKind >> 8);
    effectKey = (idType << 24) | ((idType >> 8) << 16) | *(unsigned short *) (data + 6);
    hot.vx = *(unsigned short *) (data + 8);
    hot.vy = *(unsigned short *) (data + 10);
    hot.vz = *(unsigned short *) (data + 12);
    dirVec.vx = *(unsigned short *) (data + 14);
    dirVec.vy = *(unsigned short *) (data + 16);
    dirVec.vz = *(unsigned short *) (data + 18);
    espSpawnEffectDirY(effectKey, *(short *) (data + 20), matrix, &hot, &dirVec);
    task->Data = data + 22;
    return 1;
}
