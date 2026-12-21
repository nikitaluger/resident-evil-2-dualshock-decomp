typedef struct {
    s32 w;
    u8 pad[2];
    u8 b;
    u8 c;
} S8;

void svmGetToneAtr(s16, s16, s16, S8 *);
void setVagAtr(s16, s16, s16, S8 *);

/**
 * Overrides the low-limit byte (offset 6) of one tone's VAG attribute record: fetches the record for
 * (vab, program, tone) into the local buffer, replaces that byte with the given value, and writes the
 * record back.
 */
void seqHandleDeLimitL(s16 vabId, s16 program, s16 tone, S8 atr, u8 arg5, u8 arg6, u8 arg7,
                   u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 limitL) {
    svmGetToneAtr(vabId, program, tone, &atr);
    atr.b = limitL;
    setVagAtr(vabId, program, tone, &atr);
}
