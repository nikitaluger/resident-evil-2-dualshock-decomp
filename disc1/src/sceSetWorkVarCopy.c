typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern unsigned short gSceWorkVars[];

/* SCE command: copies one 16-bit gSceWorkVars entry (indexed by the command byte) to the task data stream offset, storing 16 bits or 1 byte depending on the third byte, then advances the task data pointer by 4. Always returns 1. */ int sceSetWorkVarCopy(SCE_TASK *task) {
    unsigned int dstOffset;
    unsigned char *cmd;
    unsigned char varIndex;
    unsigned char writeWidth;

    cmd = task->Data;
    varIndex = cmd[1];
    dstOffset = cmd[2];
    writeWidth = cmd[3];
    cmd += 4;
    task->Data = cmd;
    if (writeWidth != 0) {
        *(short *) (cmd + dstOffset) = gSceWorkVars[varIndex];
    } else {
        cmd[dstOffset] = (unsigned char) gSceWorkVars[varIndex];
    }
    return 1;
}
