extern s16 gSceWorkVars[];

/* Partial SCE task view: the opcode-stream pointer lives at 0x1C. */
typedef struct {
    /* 0x00 */ u8 pad00[0x1C];
    /* 0x1C */ u8 *Data;
} SCE_TASK;

/**
 * SCE condition opcode. Reads a 6-byte record from the task's opcode stream: a
 * u16 holding the work-variable number (low byte) and the comparison operator
 * (high byte), followed by the s16 literal to compare against. Advances the
 * stream past the record and returns the truth of `gSceWorkVars[var] OP literal`:
 * 0 ==, 1 >, 2 >=, 3 <, 4 <=, 5 !=, 6 (var & literal) != 0.
 */
u32 sceCompareWorkVar(SCE_TASK *pSce) {
    s32 cmpValue;
    s32 varValue;
    u32 cmpWord;
    u8 *pData;
    u32 varNo;

    pData = pSce->Data;
    cmpWord = *(u16 *)(pData + 2);
    cmpValue = *(s16 *)(pData + 4);
    pSce->Data = pData + 6;
    varNo = cmpWord & 0xFF;
    varValue = gSceWorkVars[varNo];
    switch (cmpWord >> 8) {
    case 0:
        return varValue == cmpValue;
    case 1:
        return cmpValue < varValue;
    case 2:
        return (varValue < cmpValue) ^ 1;
    case 3:
        return varValue < cmpValue;
    case 4:
        return (cmpValue < varValue) ^ 1;
    case 5:
        return varValue != cmpValue;
    case 6:
        return (varValue & cmpValue) != 0;
    }
}
