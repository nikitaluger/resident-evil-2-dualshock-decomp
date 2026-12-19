/* identical to func_8007DCB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern struct SeqStruct* D_800EA208[32];
#define _ss_score D_800EA208

short func_800845A0(short, short*, short*);
short func_80084064(short, unsigned short, unsigned short, short);

void func_8007DC6C(short sep_access_num, short seq_num)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];
    unsigned short voll;
    unsigned short volr;
    short step;

    score->v_time_r--;
    if (score->v_time_r < 0)
    {
        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
    }
    else
    {
        step = score->unk4C;
        if (step > 0)
        {
            if (score->v_time_r % step != 0)
                goto end;
            score->vol_r--;
            if (score->vol_r >= 0)
            {
                func_800845A0(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
                if (!(voll - 1 < voll - score->vol_r && volr - 1 < volr - score->vol_r))
                {
                    if (voll == 0 || volr == 0)
                    {
                        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                    }
                    else
                    {
                        func_80084064(sep_access_num | (seq_num << 8), voll - 1, volr - 1, 1);
                    }
                }
            }
            else
            {
                func_80084064(sep_access_num | (seq_num << 8), 0, 0, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x20;
            }
        }
        else
        {
            if (step >= 0)
                goto end;
            score->vol_r += step;
            if (score->vol_r >= 0)
            {
                func_800845A0(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
                if (voll + score->unk4C < 1 && volr + score->unk4C < 1)
                {
                    func_80084064(sep_access_num | (seq_num << 8), 0, 0, 1);
                    _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                }
                if ((score->v_time_l - score->v_time_r) * -score->unk4C < score->vol_l)
                {
                    if (voll == 0 || volr == 0)
                    {
                        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                    }
                    else
                    {
                        func_80084064(sep_access_num | (seq_num << 8), voll + score->unk4C, volr + score->unk4C, 1);
                    }
                }
            }
            else
            {
                func_80084064(sep_access_num | (seq_num << 8), 0, 0, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x20;
            }
        }
        if (score->v_time_r == 0 || score->vol_r <= 0)
        {
            _ss_score[sep_access_num][seq_num].flags &= ~0x20;
        }
    }
end:
    func_800845A0(sep_access_num | (seq_num << 8), &score->unk5C, &score->unk5E);
}
