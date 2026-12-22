/* identical to func_800542B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern unsigned short gSceWorkVar[];

/**
 * SCE command that copies a script work variable into the following script data as an 8-bit or 16-bit
 * value.
 */
int sceWorkCopy(SCE_TASK *pTask) {
    unsigned int dstOffset;
    unsigned char *pData;
    unsigned char workIndex;
    unsigned char isWord;

    pData = pTask->Data;
    workIndex = pData[1];
    dstOffset = pData[2];
    isWord = pData[3];
    pData += 4;
    pTask->Data = pData;
    if (isWord != 0) {
        *(short *) (pData + dstOffset) = gSceWorkVar[workIndex];
    } else {
        pData[dstOffset] = (unsigned char) gSceWorkVar[workIndex];
    }
    return 1;
}
