/* identical to func_80056644 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
void spawnEspEffect(unsigned int, int, void *, SVECTOR *);

/**
 * Script command that spawns an ESP effect from packed SCE task data, resolving its work matrix and
 * advancing the task data pointer.
 */
int sceSpawnEffectTask(SCE_TASK *task) {
    unsigned char *data;
    unsigned int packedId;
    int matrixIndex;
    unsigned int effectBits;
    SVECTOR pos;
    void *matrix;

    data = task->Data;
    packedId = *(unsigned short *) (data + 2);
    matrixIndex = *(unsigned short *) (data + 4);
    matrix = getWorkMatrix(matrixIndex & 0xFF, matrixIndex >> 8);
    matrixIndex = *(unsigned short *) (data + 6);
    effectBits = (packedId << 24) | ((packedId >> 8) << 16) | matrixIndex;
    pos.vx = *(unsigned short *) (data + 8);
    pos.vy = *(unsigned short *) (data + 10);
    pos.vz = *(unsigned short *) (data + 12);
    spawnEspEffect(effectBits, (*(unsigned short *) (data + 14) << 16) | data[1], matrix, &pos);
    task->Data = data + 16;
    return 1;
}
