/* Sequencer ADSR handler for one tone (one of the seqHandleDeAdsr* family):
   refreshes the tone attributes, builds the ADSR work record from the tone's
   f10/f12 rates, overrides the record's f2 with the saved f24 byte and clears
   fA, packs the ADSR back into f10/f12, then writes the VAG attributes. */

typedef struct {
    u8 pad[0xA];
    u8 fA;
    u8 pad1[0x10 - 0xB];
    s16 f10;
    s16 f12;
    u8 pad2[0x24 - 0x14];
    u8 f24;
    u8 pad3[3];
} ToneAtr;

typedef struct {
    u8 pad[6];
    s16 f2;
    u8 pad2[4];
    s16 fA;
    u8 pad3[4];
} AdsrWork;

void svmGetToneAtr(s16 a0, s16 a1, s16 a2, ToneAtr *s);
void unpackSPUEnvelope(u16 a0, u16 a1, AdsrWork *out);
void packAdsr(AdsrWork *in, s16 *o1, s16 *o2);
void setVagAtr(s16 a0, s16 a1, s16 a2, ToneAtr *s);

void seqHandleDeAdsrSrL(s16 arg0, s16 arg1, s16 arg2, ToneAtr s) {
    AdsrWork adsr;
    s32 savedByte;

    savedByte = s.f24;
    svmGetToneAtr(arg0, arg1, arg2, &s);
    unpackSPUEnvelope(s.f10, s.f12, &adsr);
    adsr.fA = 0;
    adsr.f2 = savedByte;
    packAdsr(&adsr, &s.f10, &s.f12);
    setVagAtr(arg0, arg1, arg2, &s);
}
