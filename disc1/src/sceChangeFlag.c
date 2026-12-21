typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern unsigned int *gSceFlagBanks[];

/**
 * Modifies a flag bit in the selected SCE flag-group bank. Reads (group, bit, op) from the script
 * stream and clears (0), sets (1), or toggles (7) the bit, then advances the script pointer.
 */
int sceChangeFlag(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned char group;
    int bitNo;
    int op;
    unsigned int *flagWord;
    unsigned int baseBit;
    int bit;

    pData = pSce->Data;
    group = pData[1];
    bitNo = pData[2];
    op = pData[3];
    pSce->Data = pData + 4;
    flagWord = gSceFlagBanks[group] + (bitNo >> 5);
    bit = bitNo & 0x1F;
    baseBit = 0x80000000U;
    switch (op) {
    case 0:
        *flagWord &= ~(baseBit >> bit);
        return 1;
    case 1:
        *flagWord |= baseBit >> bit;
        return 1;
    case 7:
        *flagWord ^= baseBit >> bit;
        return 1;
    }
    return 1;
}
