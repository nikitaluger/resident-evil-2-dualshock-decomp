typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char Cc_ctr;
    unsigned char Cc_cnt;
    unsigned char Cc_wait;
    unsigned char Cc_num;
    unsigned short Cc_pos_x;
    unsigned short Cc_pos_y;
    unsigned char pad8[0x30];
    short Cc_dr_rect[2][4];
    void *pOm;
} CC_PARTS_WORK;

typedef struct {
    CC_PARTS_WORK Cc_parts[30];
    unsigned char pad[2];
    unsigned char Ccol_no;
    unsigned char Ctex_old;
} CC_WORK;

extern CC_WORK g_ccWork;
#define D_800D6C48 g_ccWork

/**
 * Script command that finds the CC sprite part owned by the task's work object and updates its
 * animation control, count, wait, and frame values from script data.
 */
int sceExecCcCommand(SCE_TASK *task) {
    CC_PARTS_WORK *part;
    unsigned int partCount;
    unsigned int i;
    unsigned char *data;

    partCount = D_800D6C48.Ccol_no;
    for (i = 0; i < partCount; i++) {
        part = &D_800D6C48.Cc_parts[i];
        if ((void *) part->pOm == task->pWork) goto step;
    }
    goto end;
step:
    data = task->Data;
    part->Cc_ctr = data[1] | (part->Cc_ctr & 0xC0);
    part->Cc_cnt = data[2];
    part->Cc_wait = data[3];
    part->Cc_num = data[4];
end:
    task->Data += 5;
    return 1;
}
