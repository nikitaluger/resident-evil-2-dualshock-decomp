/* identical to func_8007B888 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    s16 rate;
    u8 pad[8];
    s16 arMode;
    u8 pad2[6];
} AdsrUnpacked;

void svmGetToneAtr(s16 vabId, s16 program, s16 tone, SeqToneAttr *attr);
void svmUnpackAdsr(u16 adsr1, u16 adsr2, AdsrUnpacked *out);
void svmPackAdsr(AdsrUnpacked *in, s16 *adsr1, s16 *adsr2);
void svmSetToneAtr(s16 vabId, s16 program, s16 tone, SeqToneAttr *attr);

/**
 * SEQ data-entry callback for ADSR attack rate (exponential mode).
 * Loads the tone attribute, unpacks its ADSR fields, applies the supplied value
 * as the attack rate with exponential mode enabled, then packs and stores it back.
 */
void seqSetAdsrArExp(s16 vabId, s16 program, s16 tone, SeqToneAttr attr) {
    AdsrUnpacked unpacked;
    s32 value;

    value = attr.value;
    svmGetToneAtr(vabId, program, tone, &attr);
    svmUnpackAdsr(attr.adsr1, attr.adsr2, &unpacked);
    unpacked.arMode = 1;
    unpacked.rate = value;
    svmPackAdsr(&unpacked, &attr.adsr1, &attr.adsr2);
    svmSetToneAtr(vabId, program, tone, &attr);
}
