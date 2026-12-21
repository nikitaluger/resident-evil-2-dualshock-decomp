void svmGetToneAtr(s16, s16, s16, s32 *);
void setVagAtr(s16, s16, s16, s32 *);

/**
 * Overrides the priority byte of one tone's VAG attribute record: fetches the record for (vab,
 * program, tone) into the local buffer, replaces its first byte with the given priority, and writes
 * the record back.
 */
void seqHandleDePriority(s16 vabId, s16 program, s16 tone, s32 atrWord, u8 arg4, u8 arg5, u8 arg6,
                   u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 priority) {
    svmGetToneAtr(vabId, program, tone, &atrWord);
    *(u8 *)&atrWord = priority;
    setVagAtr(vabId, program, tone, &atrWord);
}
