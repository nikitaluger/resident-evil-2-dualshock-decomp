typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

void *sceGetWorkMatrix(signed char, signed char);
void espKill(unsigned char, unsigned char, void *);

/* Executes an SCE effect command that kills matching ESP slots using a resolved work matrix: reads id/type and matrix kind/no from task data, resolves the matrix via sceGetWorkMatrix, calls espKill, then advances the data pointer by 5 bytes. */ int sceExecEspCommandMat(SCE_TASK *task) {
    unsigned char *data;
    void *matrix;

    data = task->Data;
    matrix = sceGetWorkMatrix((signed char) data[3], (signed char) data[4]);
    espKill(task->Data[1], task->Data[2], matrix);
    task->Data += 5;
    return 1;
}
