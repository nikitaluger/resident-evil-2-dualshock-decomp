/* Direct-edit work buffer for the ADSR handlers: 0x00-0x17 is a VAG
   attribute record (filled by svmGetToneAtr, written back by setVagAtr)
   and 0x24 carries the parameter byte of the sequence event. */
typedef struct {
    u8 pad0[0x10];
    s16 adsr1;  /* 0x10: SPU ADSR1 register word */
    s16 adsr2;  /* 0x12: SPU ADSR2 register word */
    u8 pad1[0x10];
    u8 param;   /* 0x24: ADSR parameter from the event */
    u8 pad2[3];
} ToneEditParam;

/* ADSR fields decoded from / encoded into the register words: only the
   sustain direction bit (ADSR2 bit 14) is touched by this handler. */
typedef struct {
    u8 pad[0x10];
    s16 sustainDir;
} AdsrFields;

void svmGetToneAtr(s16 vabId, s16 program, s16 tone, ToneEditParam *atr);
void packAdsr(AdsrFields *in, s16 *o1, s16 *o2);
void setVagAtr(s16 vabId, s16 program, s16 tone, ToneEditParam *atr);

/**
 * Handles the DE_ADSR_SR (sustain rate) direct-edit event for a tone: reads the
 * tone's current VAG attributes, maps the event parameter to the sustain
 * direction bit (1-0x3F increasing, 0x40-0x7F decreasing), re-encodes the ADSR
 * words and writes the updated attributes back into the VAG table.
 */
void seqHandleDeAdsrSr(s16 vabId, s16 program, s16 tone, ToneEditParam atr) {
    AdsrFields fields;
    s32 param;

    param = atr.param;
    svmGetToneAtr(vabId, program, tone, &atr);
    if ((param & 0xFF) != 0 && (u32)(param & 0xFF) < 0x40) {
        fields.sustainDir = 0;
    } else if ((u32)(param - 0x40) < 0x40) {
        fields.sustainDir = 1;
    }
    packAdsr(&fields, &atr.adsr1, &atr.adsr2);
    setVagAtr(vabId, program, tone, &atr);
}
