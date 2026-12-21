/* identical to func_800543B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern unsigned int *gSceFlagWork[];

/* SCE task flag command: reads flag group, bit index and operation from task data (advancing the cursor by 4), then clears (op 0), sets (op 1) or toggles (op 7) the corresponding bit in the selected flag work array; always returns 1. */ int sceWorkFlag(SCE_TASK *task) {
    unsigned char *data;
    unsigned char flagGroup;
    int bitIndex;
    int op;
    unsigned int *flagPtr;
    unsigned int signBit;
    int bitNo;

    data = task->Data;
    flagGroup = data[1];
    bitIndex = data[2];
    op = data[3];
    task->Data = data + 4;
    flagPtr = gSceFlagWork[flagGroup] + (bitIndex >> 5);
    bitNo = bitIndex & 0x1F;
    signBit = 0x80000000U;
    switch (op) {
    case 0:
        *flagPtr &= ~(signBit >> bitNo);
        return 1;
    case 1:
        *flagPtr |= signBit >> bitNo;
        return 1;
    case 7:
        *flagPtr ^= signBit >> bitNo;
        return 1;
    }
    return 1;
}
