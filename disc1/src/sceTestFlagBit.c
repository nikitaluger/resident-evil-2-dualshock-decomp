typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[2];
    unsigned short Bit_OnOff;
} CK;

extern unsigned int *gSceFlagBanks[];

/**
 * Evaluates one script flag-test command: reads the bank byte and the 16-bit bit spec from the task's
 * command stream, advances the stream by four bytes, and returns 1 when the addressed bit of
 * gSceFlagBanks is set (or clear, when the spec's high byte is zero).
 */
int sceTestFlagBit(SCE_TASK *pTask) {
    unsigned char *pCmd;
    int bankIndex;
    int bitSpec;
    int result;
    unsigned int *pWord;

    pCmd = pTask->Data;
    bankIndex = pCmd[1];
    bitSpec = ((CK *) pCmd)->Bit_OnOff;
    pTask->Data = pCmd + 4;
    pWord = gSceFlagBanks[bankIndex] + ((bitSpec >> 5) & 7);
    if (*pWord & (0x80000000U >> (bitSpec & 0x1F))) {
        result = 1;
    } else {
        result = 0;
    }
    if ((bitSpec >> 8) == 0) {
        result ^= 1;
    }
    return result;
}
