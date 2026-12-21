/* identical to func_8007BB54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[0xA];
    u8 fA;
    u8 pad1[0x10 - 0xB];
    s16 adsr1;
    s16 adsr2;
    u8 pad2[0x24 - 0x14];
    u8 value;
    u8 pad3[3];
} SeqToneAttr;

typedef struct {
    u8 pad[6];
    s16 sustainRate;
    u8 pad2[4];
    s16 srMode;
    u8 pad3[4];
} AdsrUnpacked;

void svmGetToneAtr(s16 vabId, s16 program, s16 tone, SeqToneAttr *attr);
void svmUnpackAdsr(u16 adsr1, u16 adsr2, AdsrUnpacked *out);
void svmPackAdsr(AdsrUnpacked *in, s16 *adsr1, s16 *adsr2);
void svmSetToneAtr(s16 vabId, s16 program, s16 tone, SeqToneAttr *attr);

/**
 * SEQ data-entry callback for ADSR sustain rate (exponential/decrease mode).
 * Loads the tone attribute, unpacks its ADSR fields, applies the supplied value
 * as the sustain rate with the sustain-rate mode bit enabled, then packs and stores it back.
 */
void seqSetAdsrSustainRateExp(s16 vabId, s16 program, s16 tone, SeqToneAttr attr) {
    AdsrUnpacked unpacked;
    s32 value;

    value = attr.value;
    svmGetToneAtr(vabId, program, tone, &attr);
    svmUnpackAdsr(attr.adsr1, attr.adsr2, &unpacked);
    unpacked.srMode = 1;
    unpacked.sustainRate = value;
    svmPackAdsr(&unpacked, &attr.adsr1, &attr.adsr2);
    svmSetToneAtr(vabId, program, tone, &attr);
}
