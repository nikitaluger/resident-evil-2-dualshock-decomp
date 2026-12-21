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

/* SCE command that sets free0 or free1 of a WORK_ROT work struct at pWork from a u16 at data+2, selected by data[1] (0->free0, 1->free1), then advances the task data pointer by 4 bytes and returns 1. */ int sceSetWorkRotFree(SCE_TASK *task) {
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
