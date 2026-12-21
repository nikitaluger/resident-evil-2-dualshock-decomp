typedef struct {
    u8 pad0[0x10];
    s16 adsr1;  /* 0x10: first ADSR envelope word */
    s16 adsr2;  /* 0x12: second ADSR envelope word */
    u8 pad1[0x10];
    u8 param;   /* 0x24: parameter byte of the data-entry event */
    u8 pad2[3];
} ToneEditParam;

typedef struct {
    u8 pad[4];
    s16 sl;     /* 0x04: field this handler overwrites (low nibble of adsr1) */
    u8 pad1[0xC];
} AdsrWork;

void svmGetToneAtr(s16 vabId, s16 program, s16 tone, ToneEditParam *atr);
void unpackSPUEnvelope(u16 adsr1, u16 adsr2, AdsrWork *out);
void packAdsr(AdsrWork *in, s16 *o1, s16 *o2);
void setVagAtr(s16 vabId, s16 program, s16 tone, ToneEditParam *atr);

/**
 * Handles the DE_ADSR_SL direct-edit event for a tone: refreshes the tone's VAG
 * attributes, decodes its ADSR envelope words, inserts the event parameter into
 * the sustain-level field, re-encodes the envelope and writes the attributes
 * back to the VAG table.
 */
void seqHandleDeAdsrSl(s16 vabId, s16 program, s16 tone, ToneEditParam atr) {
    AdsrWork adsr;
    s32 param;

    param = atr.param;
    svmGetToneAtr(vabId, program, tone, &atr);
    unpackSPUEnvelope(atr.adsr1, atr.adsr2, &adsr);
    adsr.sl = param;
    packAdsr(&adsr, &atr.adsr1, &atr.adsr2);
    setVagAtr(vabId, program, tone, &atr);
}
