/* identical to func_80083C2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    s16 unke;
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
    char field_7_fake_program;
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
} struct_svm;
typedef struct {
    u8 prior, mode, vol, pan, center, shift, min, max, vibW, vibT, porW, porT, pbmin, pbmax, reserved1, reserved2;
    u16 adsr1, adsr2;
    s16 prog, vag;
    s16 reserved[4];
} VagAtr;
extern SpuVoice gSvmVoice[24];
extern struct_svm g_svmCur;
extern VagAtr* g_svmTn;
extern s16 g_svmVoiceRegBuf[24*8];
extern u8 g_svmVoiceRegDirty[24];

short svmCalcPitch(unsigned short note, unsigned short fine);
/**
 * Applies a pitch bend to an SPU voice that belongs to the given sequence, VAB and program: it
 * recomputes the note and fine-tune from the tone's pitch-bend range, writes the resulting pitch to
 * the voice's pitch register and marks the register dirty. Returns 1 when the bend was applied, or 0
 * when the voice is not the one being addressed.
 */
short svmApplyPitchBend(short voice, short seq_sep_no, short vabId, short prog, unsigned short pbend)
{
    short bendAmount;
    unsigned short tone;
    unsigned short fine;
    unsigned short base;
    unsigned short note;

    bendAmount = pbend - 64;
    if (gSvmVoice[voice].unke == seq_sep_no && gSvmVoice[voice].vabId == vabId &&
        gSvmVoice[voice].prog == prog)
        {
        tone = gSvmVoice[voice].tone + g_svmCur.field_7_fake_program * 16;
        base = gSvmVoice[voice].note;
        if (bendAmount > 0)
        {
            note = gSvmVoice[voice].note + (bendAmount * g_svmTn[tone].pbmax) / 0x3F;
            fine = ((bendAmount * g_svmTn[tone].pbmax) % 0x3F) * 2;
        }
        else
        {
            note = base;
            if (bendAmount < 0)
            {
                note = (base + (bendAmount * g_svmTn[tone].pbmin) / 0x40) - 1;
                fine = (((bendAmount * g_svmTn[tone].pbmin) % 0x40) * 2) + 0x7F;
            }
            else
            {
                fine = 0;
            }
        }
        g_svmCur.tone = gSvmVoice[voice].tone;
        g_svmCur.voice = voice;
        g_svmVoiceRegBuf[voice * 8 + 2] = svmCalcPitch(note, fine);
        g_svmVoiceRegDirty[voice] |= 4;
        return 1;
    }
    return 0;
}
