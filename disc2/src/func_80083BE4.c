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
extern SpuVoice D_800CBC88[24];
extern struct_svm D_800DCBE8;
extern VagAtr* D_800D7804;
extern s16 D_800DCC68[24*8];
extern u8 D_800D4C38[24];

short func_80082FC8(unsigned short note, unsigned short fine);
short func_80083BE4(short voice, short seq_sep_no, short vabId, short prog, unsigned short pbend)
{
    short amount;
    unsigned short tone;
    unsigned short fine;
    unsigned short base;
    unsigned short note;

    amount = pbend - 64;
    if (D_800CBC88[voice].unke == seq_sep_no && D_800CBC88[voice].vabId == vabId &&
        D_800CBC88[voice].prog == prog)
        {
        tone = D_800CBC88[voice].tone + D_800DCBE8.field_7_fake_program * 16;
        base = D_800CBC88[voice].note;
        if (amount > 0)
        {
            note = D_800CBC88[voice].note + (amount * D_800D7804[tone].pbmax) / 0x3F;
            fine = ((amount * D_800D7804[tone].pbmax) % 0x3F) * 2;
        }
        else
        {
            note = base;
            if (amount < 0)
            {
                note = (base + (amount * D_800D7804[tone].pbmin) / 0x40) - 1;
                fine = (((amount * D_800D7804[tone].pbmin) % 0x40) * 2) + 0x7F;
            }
            else
            {
                fine = 0;
            }
        }
        D_800DCBE8.tone = D_800CBC88[voice].tone;
        D_800DCBE8.voice = voice;
        D_800DCC68[voice * 8 + 2] = func_80082FC8(note, fine);
        D_800D4C38[voice] |= 4;
        return 1;
    }
    return 0;
}
