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
 * Sound driver decrescendo ramp for one sequence channel. Each tick it counts the fade timer down and
 * lowers the right volume by the step, re-clamping through SsVmGetSeqVol/SsVmSetSeqVol, and clears the
 * ramp-active flag (0x20) once the fade completes or the volume reaches zero. Left/right volumes are
 * then written back to the channel.
 */
void SsSndDecrescendo(short bank, short seq)
{
    struct SeqStruct* score = &_ss_score[bank][seq];
    unsigned short volL;
    unsigned short volR;
    short volStep;

    score->v_time_r--;
    if (score->v_time_r < 0)
    {
        _ss_score[bank][seq].flags &= ~0x20;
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
                if (!(volL - 1 < volL - score->vol_r && volR - 1 < volR - score->vol_r))
                {
                    if (volL == 0 || volR == 0)
                    {
                        _ss_score[bank][seq].flags &= ~0x20;
                    }
                    else
                    {
                        SsVmSetSeqVol(bank | (seq << 8), volL - 1, volR - 1, 1);
                    }
                }
            }
            else
            {
                SsVmSetSeqVol(bank | (seq << 8), 0, 0, 1);
                _ss_score[bank][seq].flags &= ~0x20;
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
                if (volL + score->unk4C < 1 && volR + score->unk4C < 1)
                {
                    SsVmSetSeqVol(bank | (seq << 8), 0, 0, 1);
                    _ss_score[bank][seq].flags &= ~0x20;
                }
                if ((score->v_time_l - score->v_time_r) * -score->unk4C < score->vol_l)
                {
                    if (volL == 0 || volR == 0)
                    {
                        _ss_score[bank][seq].flags &= ~0x20;
                    }
                    else
                    {
                        SsVmSetSeqVol(bank | (seq << 8), volL + score->unk4C, volR + score->unk4C, 1);
                    }
                }
            }
            else
            {
                SsVmSetSeqVol(bank | (seq << 8), 0, 0, 1);
                _ss_score[bank][seq].flags &= ~0x20;
            }
        }
        if (score->v_time_r == 0 || score->vol_r <= 0)
        {
            _ss_score[bank][seq].flags &= ~0x20;
        }
    }
end:
    SsVmGetSeqVol(bank | (seq << 8), &score->unk5C, &score->unk5E);
}
