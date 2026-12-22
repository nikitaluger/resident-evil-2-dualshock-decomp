/* identical to func_80056B8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[4];
    unsigned int Routine_word;
    unsigned char pad8[0x14C - 8];
    unsigned char Move_no;
    unsigned char Move_cnt;
    unsigned char pad14E[0x1CC - 0x14E];
    unsigned short Sce_flg;
    unsigned char pad1CE[6];
    unsigned short Sce_free0;
    unsigned short Sce_free1;
} WORK;

/**
 * SCE command that starts a move on the task's work object by setting its routine/mode, move number,
 * and flags, clearing move counters, then advancing script data.
 */
int sceSetMove(SCE_TASK *task) {
    unsigned char *data;
    WORK *work;
    unsigned int Move_no;
    unsigned short Flg;
    unsigned int Mode;

    data = task->Data;
    work = (WORK *) task->pWork;
    Move_no = data[2];
    Flg = data[3];
    Mode = data[1];
    work->Move_cnt = 0;
    work->Sce_free0 = 0;
    work->Sce_free1 = 0;
    *(unsigned int *) &work->Routine_word = (Mode << 8) | 4;
    work->Move_no = Move_no;
    work->Sce_flg = Flg;
    task->Data += 4;
    return 1;
}
