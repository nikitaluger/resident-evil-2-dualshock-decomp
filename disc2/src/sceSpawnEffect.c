/* identical to func_800567B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
void spawnEffect(unsigned int, int, void *, SVECTOR *, SVECTOR *);

/**
 * Script command that spawns an effect from packed SCE task data, resolving its work matrix and
 * advancing the task data pointer.
 */
int sceSpawnEffect(SCE_TASK *task) {
    unsigned char *data;
    unsigned int packedId;
    int matrixIndex;
    unsigned int effectBits;
    void *matrix;
    SVECTOR hotPos;
    SVECTOR cdir;

    data = task->Data;
    packedId = *(unsigned short *) (data + 2);
    matrixIndex = (short) ((unsigned short *) data)[2];
    matrix = getWorkMatrix((signed char) matrixIndex, matrixIndex >> 8);
    effectBits = (packedId << 24) | ((packedId >> 8) << 16) | *(unsigned short *) (data + 6);
    hotPos.vx = *(unsigned short *) (data + 8);
    hotPos.vy = *(unsigned short *) (data + 10);
    hotPos.vz = *(unsigned short *) (data + 12);
    cdir.vx = *(unsigned short *) (data + 14);
    cdir.vy = *(unsigned short *) (data + 16);
    cdir.vz = *(unsigned short *) (data + 18);
    spawnEffect(effectBits, (*(unsigned short *) (data + 20) << 16) | data[1], matrix, &hotPos, &cdir);
    task->Data = data + 22;
    return 1;
}
