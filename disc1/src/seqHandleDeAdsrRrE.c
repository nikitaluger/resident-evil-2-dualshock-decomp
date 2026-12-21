typedef struct {
    u8 reserved0[0xA];
    u8 attr0A;
    u8 reserved1[0x10 - 0xB];
    s16 adsr1;
    s16 adsr2;
    u8 reserved2[0x24 - 0x14];
    u8 releaseRate;
    u8 reserved3[3];
} ToneAtr;

typedef struct {
    u8 reserved0[8];
    s16 releaseRate;
    u8 reserved1[0xE - 0xA];
    s16 expFlag;
    u8 reserved2[2];
} AdsrWork;

void svmGetToneAtr(s16 vabId, s16 program, s16 tone, ToneAtr *atr);
void packAdsr(AdsrWork *in, s16 *o1, s16 *o2);
void setVagAtr(s16 vabId, s16 program, s16 tone, ToneAtr *atr);

/**
 * Re-packs the ADSR envelope of one tone in exponential release-rate mode: it
 * saves the tone's release rate, refreshes the tone attributes, builds an ADSR
 * work record with the exponential flag set and that release rate, packs it
 * into the tone's ADSR registers, and writes the attributes back.
 */
void seqHandleDeAdsrRrE(s16 vabId, s16 program, s16 tone, ToneAtr atr) {
    AdsrWork adsr;
    s32 releaseRate;

    releaseRate = atr.releaseRate;
    svmGetToneAtr(vabId, program, tone, &atr);
    adsr.expFlag = 1;
    adsr.releaseRate = releaseRate;
    packAdsr(&adsr, &atr.adsr1, &atr.adsr2);
    setVagAtr(vabId, program, tone, &atr);
}
