/* Tone attribute block touched by the seqHandleDe* family: the two ADSR
 * register words at 0x10/0x12, the patched parameter byte at 0xA and the
 * source parameter byte at 0x24. */
typedef struct {
    u8 pad[0xA];
    u8 portaDepth;       /* portamento depth, patched by seqHandleDePortaDepth */
    u8 pad1[0x10 - 0xB];
    s16 adsr1;
    s16 adsr2;
    u8 pad2[0x24 - 0x14];
    u8 paramByte;        /* parameter copied into the patched field */
    u8 pad3[3];
} ToneAttr;

/* Raw 0x12-byte ADSR work record read by packAdsr. */
typedef struct {
    u8 b[0x12];
} AdsrWork;

void svmGetToneAtr(s16 a0, s16 a1, s16 a2, ToneAttr *tone);
void packAdsr(AdsrWork *in, s16 *adsr1, s16 *adsr2);
void setVagAtr(s16 a0, s16 a1, s16 a2, ToneAttr *tone);

/**
 * Sequencer handler for the portamento-depth parameter: saves the tone's
 * parameter byte, refreshes the tone attributes from the voice table, patches
 * the portamento depth, repacks the two ADSR register words and writes the
 * attributes back.
 */
void seqHandleDePortaDepth(s16 arg0, s16 arg1, s16 arg2, ToneAttr tone) {
    AdsrWork adsr;
    s32 savedParam;

    savedParam = tone.paramByte;
    svmGetToneAtr(arg0, arg1, arg2, &tone);
    tone.portaDepth = savedParam;
    packAdsr(&adsr, &tone.adsr1, &tone.adsr2);
    setVagAtr(arg0, arg1, arg2, &tone);
}
