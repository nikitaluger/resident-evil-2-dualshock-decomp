/* identical to func_800570BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x1D4];
    unsigned short free0;
    unsigned short free1;
} WORK_ROT;

/**
 * SCE script command that stores a 16-bit value from the task stream into the work object's free0 or
 * free1 slot (selected by data[1]), then advances the stream by 4 bytes.
 */
int sceSetWorkFreeWord(SCE_TASK *task) {
    unsigned char *data;

    data = task->Data;
    switch (data[1]) {
    case 0:
        ((WORK_ROT *) task->pWork)->free0 = *(unsigned short *) (data + 2);
        break;
    case 1:
        ((WORK_ROT *) task->pWork)->free1 = *(unsigned short *) (data + 2);
        break;
    }
    task->Data += 4;
    return 1;
}
