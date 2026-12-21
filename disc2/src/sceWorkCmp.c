/* identical to func_80054474 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gSceWorkVar[];

/**
 * SCE script condition: compares a script work variable against an immediate value.
 *
 * Reads a packed operator/variable word and a compare value from the script data
 * stream, advances the stream, and returns whether the selected comparison is true.
 */
u32 sceWorkCmp(u8 *pSce) {
    s32 cmpValue;
    s32 workValue;
    u32 cmpWord;
    u8 *pData;
    u32 varNo;

    pData = *(u8 **)(pSce + 0x1C);
    cmpWord = *(u16 *)(pData + 2);
    cmpValue = *(s16 *)(pData + 4);
    *(u8 **)(pSce + 0x1C) = pData + 6;
    varNo = cmpWord & 0xFF;
    workValue = gSceWorkVar[varNo];
    switch (cmpWord >> 8) {
    case 0:
        return workValue == cmpValue;
    case 1:
        return cmpValue < workValue;
    case 2:
        return (workValue < cmpValue) ^ 1;
    case 3:
        return workValue < cmpValue;
    case 4:
        return (cmpValue < workValue) ^ 1;
    case 5:
        return workValue != cmpValue;
    case 6:
        return (workValue & cmpValue) != 0;
    }
}
