/* identical to func_80054354 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[2];
    unsigned short Bit_OnOff;
} CK;

extern unsigned int *gSceFlagWork[];

/**
 * Checks a script flag bit selected by the command data and returns the condition result, inverted
 * when the command's invert flag is clear.
 */
int sceCheckFlag(SCE_TASK *pSce) {
    unsigned char *pData;
    int bank;
    int flagSpec;
    int result;
    unsigned int *flagWord;

    pData = pSce->Data;
    bank = pData[1];
    flagSpec = ((CK *) pData)->Bit_OnOff;
    pSce->Data = pData + 4;
    flagWord = gSceFlagWork[bank] + ((flagSpec >> 5) & 7);
    if (*flagWord & (0x80000000U >> (flagSpec & 0x1F))) {
        result = 1;
    } else {
        result = 0;
    }
    if ((flagSpec >> 8) == 0) {
        result ^= 1;
    }
    return result;
}
