/* identical to func_8007D994 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern struct SeqStruct* gSeqTrackWork[32];
#define _ss_score gSeqTrackWork

short ssGetSeqVol(short, short*, short*);
short ssSetSeqVol(short, unsigned short, unsigned short, short);

/**
 * Advances a per-sequence volume fade-in for a SEP track each tick, ramping the sequence volume toward
 * maximum (0x7F) according to the configured step and time counters and clearing the fade flag when
 * complete. Refreshes the cached sequence volume values after updating.
 */
void ssSeqVolumeFadeIn(short accessNum, short seqIndex)
{
    struct SeqStruct* score = &_ss_score[accessNum][seqIndex];
    unsigned short curVolL;
    unsigned short curVolR;
    short volStep;

    score->v_time_r--;
    if (score->v_time_r < 0)
    {
        _ss_score[accessNum][seqIndex].flags &= ~0x10;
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
                ssGetSeqVol(accessNum | (seqIndex << 8), (short*)&curVolL, (short*)&curVolR);
                if (curVolL + 1 <= curVolL + score->vol_r)
                {
                    ssSetSeqVol(accessNum | (seqIndex << 8), curVolL + 1, curVolR + 1, 1);
                }
            }
            else
            {
                ssSetSeqVol(accessNum | (seqIndex << 8), 0x7F, 0x7F, 1);
                _ss_score[accessNum][seqIndex].flags &= ~0x10;
            }
        }
        else
        {
            if (volStep >= 0)
                goto end;
            score->vol_r += volStep;
            if (score->vol_r >= 0)
            {
                ssGetSeqVol(accessNum | (seqIndex << 8), (short*)&curVolL, (short*)&curVolR);
                if (curVolL - score->unk4C >= 0x7F && curVolR - score->unk4C >= 0x7F)
                {
                    ssSetSeqVol(accessNum | (seqIndex << 8), 0x7F, 0x7F, 1);
                    _ss_score[accessNum][seqIndex].flags &= ~0x10;
                }
                if ((score->v_time_l - score->v_time_r) * -score->unk4C < score->vol_l)
                {
                    ssSetSeqVol(accessNum | (seqIndex << 8), curVolL - score->unk4C, curVolR - score->unk4C, 1);
                }
            }
            else
            {
                ssSetSeqVol(accessNum | (seqIndex << 8), 0x7F, 0x7F, 1);
                _ss_score[accessNum][seqIndex].flags &= ~0x10;
            }
        }
        if (score->v_time_r == 0 || score->vol_r <= 0)
        {
            _ss_score[accessNum][seqIndex].flags &= ~0x10;
        }
    }
end:
    ssGetSeqVol(accessNum | (seqIndex << 8), &score->unk5C, &score->unk5E);
}
