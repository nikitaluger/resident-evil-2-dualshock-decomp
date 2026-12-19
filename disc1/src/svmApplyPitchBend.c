typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk04;
    u16 unk6;
    s16 unk8;
    char unka;
    char unkb;
    s16 unkc;
    s16 note;
    s16 seqSepNo;
    s16 unk10;
    s16 prog;
    s16 tone;
    s16 vabId;
    s16 unk18;
    u8 pad4[1];
    u8 unk1b;
    s16 auto_vol;
    s16 unk1e;
    s16 unk20;
    s16 unk22;
    s16 start_vol;
    s16 end_vol;
    s16 auto_pan;
    s16 unk2a;
    s16 unk2c;
    s16 unk2e;
    s16 start_pan;
    s16 end_pan;
} SpuVoice;
typedef struct {
    char prog_tones;
    char vabId;
    char note;
    char fine;
    char volume;
    char pan;
    char prog;
    char toneBank;
    char field_8_unknown;
    char field_0x9;
    char mvol;
    char mpan;
    char tone;
    char tone_vol;
    char tone_pan;
    char tone_prior;
    char tone_center;
    unsigned char tone_shift;
    char tone_min;
    char tone_max;
    unsigned char tone_mode;
    unsigned char pad;
    short seq_sep_no;
    short tone_vag_idx;
    short voice;
    short voiceOffset;
    short field_0x1E;
} SvmState;
typedef struct {
    u8 prior, mode, vol, pan, center, shift, min, max, vibW, vibT, porW, porT, pbmin, pbmax, reserved1, reserved2;
    u16 adsr1, adsr2;
    s16 prog, vag;
    s16 reserved[4];
} VagAtr;
extern SpuVoice gSpuVoices[24];
extern SvmState gSvCurrent;
extern VagAtr* gSvVagAtr;
extern s16 gSregBuffer[24*8];
extern u8 gSvSregDirty[24];

short svmCalcPitch(unsigned short note, unsigned short fine);
/** Applies a pitch bend to one SPU voice. If the voice still belongs to the given
 *  sequence separator, VAB and program, it bends the voice's note by the tone's
 *  pitch-bend range, converts the result to an SPU pitch value, writes it into the
 *  voice's pitch register slot and marks that register dirty. Returns 1 when the
 *  bend was applied, 0 when the voice did not match. */
short svmApplyPitchBend(short voice, short seqSepNo, short vabId, short prog, unsigned short pitchBend)
{
    short bendAmount;
    unsigned short tone;
    unsigned short fine;
    unsigned short baseNote;
    unsigned short note;

    bendAmount = pitchBend - 64;
    if (gSpuVoices[voice].seqSepNo == seqSepNo && gSpuVoices[voice].vabId == vabId &&
        gSpuVoices[voice].prog == prog)
        {
        tone = gSpuVoices[voice].tone + gSvCurrent.toneBank * 16;
        baseNote = gSpuVoices[voice].note;
        if (bendAmount > 0)
        {
            note = gSpuVoices[voice].note + (bendAmount * gSvVagAtr[tone].pbmax) / 0x3F;
            fine = ((bendAmount * gSvVagAtr[tone].pbmax) % 0x3F) * 2;
        }
        else
        {
            note = baseNote;
            if (bendAmount < 0)
            {
                note = (baseNote + (bendAmount * gSvVagAtr[tone].pbmin) / 0x40) - 1;
                fine = (((bendAmount * gSvVagAtr[tone].pbmin) % 0x40) * 2) + 0x7F;
            }
            else
            {
                fine = 0;
            }
        }
        gSvCurrent.tone = gSpuVoices[voice].tone;
        gSvCurrent.voice = voice;
        gSregBuffer[voice * 8 + 2] = svmCalcPitch(note, fine);
        gSvSregDirty[voice] |= 4;
        return 1;
    }
    return 0;
}
