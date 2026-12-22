/* identical to func_80056884 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

void *getWorkMatrix(signed char, signed char);
void espKillWorkById(unsigned char, unsigned char, void *);

/**
 * ESP script command handler. Reads a five-byte command from the task's data stream: bytes 1-2 select
 * an ESP work entry (type, id) to kill and bytes 3-4 choose the matrix that entry must be attached to.
 * Advances the stream past the command and returns 1 to keep the task running.
 */
int sceExecEspKillWork(SCE_TASK *pTask) {
    unsigned char *pCmd;
    void *pMatrix;

    pCmd = pTask->Data;
    pMatrix = getWorkMatrix((signed char) pCmd[3], (signed char) pCmd[4]);
    espKillWorkById(pTask->Data[1], pTask->Data[2], pMatrix);
    pTask->Data += 5;
    return 1;
}
