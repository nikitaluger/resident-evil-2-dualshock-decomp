typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char Id;
    unsigned char Type;
    unsigned char pad2[0xA];
    short Data[4];
    short W;
} SCE_AOT;

extern SCE_AOT *gSceAotTable[];

/**
 * Executes one SCE AOT opcode: the instruction byte after the opcode selects the
 * AOT entry in gSceAotTable, the Id/Type fields of that entry are set from the
 * instruction, and its argument array (the W word when the type has the high
 * bit set, else Data) receives the three 16-bit parameters. Advances the task
 * code pointer by 10 bytes. Always returns 1.
 */
int sceAotExec(SCE_TASK *pTask) {
    unsigned int t0;
    unsigned int t1;
    unsigned int t2;
    short *pArgs;
    SCE_AOT *pEntry;
    unsigned char *pCode;

    pCode = pTask->Data;
    pEntry = gSceAotTable[(signed char) pCode[1]];
    t0 = pEntry->Type;
    pEntry->Id = pCode[2];
    pEntry->Type = pCode[3] | (t0 & 0x80);
    if (t0 & 0x80) {
        pArgs = &pEntry->W;
    } else {
        pArgs = pEntry->Data;
    }
    t0 = *(short *) (pCode + 4);
    t1 = *(short *) (pCode + 6);
    t2 = *(short *) (pCode + 8);
    pArgs[1] = t1;
    pArgs[0] = t0;
    pArgs[2] = t2;
    pTask->Data = pCode + 10;
    return 1;
}
