struct SeqStruct
{
    unsigned char pad0[0x48];
    short vol_l;
    short vol_r;
    short unk4C;
    unsigned char pad4e[0x0e];
    short unk5C;
    short unk5E;
    unsigned char pad60[0x98 - 0x60];
    unsigned int flags;
    int v_time_l;
    int v_time_r;
    unsigned char padA4[0xB0 - 0xA4];
};

extern struct SeqStruct* gSeqChannelTable[32];
#define _ss_score gSeqChannelTable

short SsVmGetSeqVol(short, short*, short*);
short SsVmSetSeqVol(short, unsigned short, unsigned short, short);

/**
 * Updates a per-sequence crescendo (volume ramp up) over time, adjusting channel volume and clearing
 * the crescendo flag when complete.
 */
void SsSndCrescendo(short bank, short seq)
{
    struct SeqStruct* score = &_ss_score[bank][seq];
    unsigned short volL;
    unsigned short volR;
    short volStep;

    score->v_time_r--;
    if (score->v_time_r < 0)
    {
        _ss_score[bank][seq].flags &= ~0x10;
    }
    else
    {
        volStep = score->unk4C;
        if (volStep > 0)
        {
            if (score->v_time_r % volStep != 0)
                goto end;
            score->vol_r--;
            if (score->vol_r >= 0)
            {
                SsVmGetSeqVol(bank | (seq << 8), (short*)&volL, (short*)&volR);
                if (volL + 1 <= volL + score->vol_r)
                {
                    SsVmSetSeqVol(bank | (seq << 8), volL + 1, volR + 1, 1);
                }
            }
            else
            {
                SsVmSetSeqVol(bank | (seq << 8), 0x7F, 0x7F, 1);
                _ss_score[bank][seq].flags &= ~0x10;
            }
        }
        else
        {
            if (volStep >= 0)
                goto end;
            score->vol_r += volStep;
            if (score->vol_r >= 0)
            {
                SsVmGetSeqVol(bank | (seq << 8), (short*)&volL, (short*)&volR);
                if (volL - score->unk4C >= 0x7F && volR - score->unk4C >= 0x7F)
                {
                    SsVmSetSeqVol(bank | (seq << 8), 0x7F, 0x7F, 1);
                    _ss_score[bank][seq].flags &= ~0x10;
                }
                if ((score->v_time_l - score->v_time_r) * -score->unk4C < score->vol_l)
                {
                    SsVmSetSeqVol(bank | (seq << 8), volL - score->unk4C, volR - score->unk4C, 1);
                }
            }
            else
            {
                SsVmSetSeqVol(bank | (seq << 8), 0x7F, 0x7F, 1);
                _ss_score[bank][seq].flags &= ~0x10;
            }
        }
        if (score->v_time_r == 0 || score->vol_r <= 0)
        {
            _ss_score[bank][seq].flags &= ~0x10;
        }
    }
end:
    SsVmGetSeqVol(bank | (seq << 8), &score->unk5C, &score->unk5E);
}
