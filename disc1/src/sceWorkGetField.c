typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short gSceWorkVars[];

int getWorkField(void *, unsigned int);

/**
 * Scene opcode handler: decodes a 3-byte command (destination work-variable index, source field id),
 * stores the selected work field as a short into gSceWorkVars, and advances the command stream.
 */
int sceWorkGetField(SCE_TASK *pSce) {
    unsigned int dstIndex;
    unsigned int fieldId;
    signed char *pCmd;

    pCmd = (signed char *) pSce->Data;
    dstIndex = pCmd[1];
    fieldId = pCmd[2];
    pSce->Data = (unsigned char *) (pCmd + 3);
    gSceWorkVars[dstIndex] = (short) getWorkField(pSce->pWork, fieldId);
    return 1;
}
