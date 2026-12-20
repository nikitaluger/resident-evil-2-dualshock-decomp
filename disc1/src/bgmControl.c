typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
#define VOID void
#define SYS_DEMO_MODE (1UL << 13)
#define BGM_CH_SFT 28
#define BGM_OP_SFT 24
#define BGM_PROG_SFT 16
#define BGM_VOL_SFT 8
#define BGM_NOP 0
#define BGM_START 1
#define BGM_STOP 2
#define BGM_RESTART 3
#define BGM_PAUSE 4
#define BGM_FADEOUT 5
#define SSPLAY_PLAY 1
#define VAB_BGM_MAIN 5
#define VAB_BGM_SUB 6
#define SysFlag(mask) (gSystemFlg & (mask))

typedef struct { USHORT left; USHORT right; } SndVolume;
typedef struct SEQCTR { UCHAR Flg; UCHAR Ctrl; SCHAR Seq_no; SCHAR Vab_id; SndVolume Vol; } SEQCTR;
typedef struct VabHdr
{
    long form;
    long ver;
    long id;
    unsigned long fsize;
    unsigned short reserved0;
    unsigned short ps;
    unsigned short ts;
    unsigned short vs;
    unsigned char mvol;
    unsigned char pan;
    unsigned char attr1;
    unsigned char attr2;
    unsigned long reserved1;
} VabHdr;
typedef struct ProgAtr
{
    unsigned char tones;
    unsigned char mvol;
    unsigned char prior;
    unsigned char mode;
    unsigned char mpan;
    char reserved0;
    short attr;
    unsigned long reserved1;
    unsigned long reserved2;
} ProgAtr;

extern ULONG gSystemFlg;
extern SEQCTR gBgmChannel[3];
#define Seq_ctr gBgmChannel
extern UCHAR gVolumeBgm;
#define Volume_Bgm gVolumeBgm
extern ULONG* pVh_tbl[8];
#define pVh_tbl pVh_tbl

void SsSeqSetVol(SHORT, SHORT, SHORT);
void SsSeqPlay(SHORT, LONG, SHORT);
void SsSeqReplayWrapper(SHORT);
void SsSeqStop(SHORT);
void SsSeqPauseWrapper(SHORT);
void SsSeqFadeOutWrapper(SHORT, LONG, LONG);
SHORT SsIsEos(SHORT, LONG);

/**
 * Handles a packed BGM control command: decodes channel/op/program/volume/pan fields, performs the
 * requested sequence action (start/stop/restart/pause/fadeout), and updates the target VAB header
 * or program volume/pan when specified.
 */
VOID bgmControl(ULONG bgmCode)
{
    USHORT seqVol;
    UCHAR ch;
    UCHAR cmd;
    UCHAR progIdx;
    UCHAR vol;
    UCHAR pan;
    ULONG* pVh;
    ProgAtr* pVh_prog;

    if (SysFlag(SYS_DEMO_MODE))
    {
        return;
    }
    ch = bgmCode >> BGM_CH_SFT;
    cmd = bgmCode >> BGM_OP_SFT & 0xF;
    progIdx = bgmCode >> BGM_PROG_SFT;
    vol = bgmCode >> BGM_VOL_SFT;
    pan = bgmCode;
    if (Seq_ctr[ch].Ctrl == 0xFF)
    {
        return;
    }
    if (Seq_ctr[ch].Seq_no == -1)
    {
        return;
    }
    if (ch != 0)
    {
        pVh = pVh_tbl[VAB_BGM_SUB];
    }
    else
    {
        pVh = pVh_tbl[VAB_BGM_MAIN];
    }
    switch (cmd)
    {
    case BGM_NOP:
        break;
    case BGM_START:
        seqVol = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        SsSeqSetVol(Seq_ctr[ch].Seq_no, seqVol, seqVol);
        SsSeqPlay(Seq_ctr[ch].Seq_no, SSPLAY_PLAY, 1);
        Seq_ctr[ch].Flg = 1;
        break;
    case BGM_STOP:
        if (Seq_ctr[ch].Flg == 0)
        {
            break;
        }
        if (SsIsEos(Seq_ctr[ch].Seq_no, 0) != 0)
        {
            SsSeqSetVol(Seq_ctr[ch].Seq_no, 0, 0);
            SsSeqStop(Seq_ctr[ch].Seq_no);
        }
        Seq_ctr[ch].Flg = 2;
        break;
    case BGM_RESTART:
        seqVol = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        SsSeqSetVol(Seq_ctr[ch].Seq_no, seqVol, seqVol);
        SsSeqReplayWrapper(Seq_ctr[ch].Seq_no);
        Seq_ctr[ch].Flg = 1;
        break;
    case BGM_PAUSE:
        SsSeqSetVol(Seq_ctr[ch].Seq_no, 0, 0);
        SsSeqPauseWrapper(Seq_ctr[ch].Seq_no);
        Seq_ctr[ch].Flg = 4;
        break;
    case BGM_FADEOUT:
        SsSeqFadeOutWrapper(Seq_ctr[ch].Seq_no, 127, 90);
        Seq_ctr[ch].Flg = 50;
    }
    if (vol != 0)
    {
        vol--;
        pVh_prog = (ProgAtr*)((VabHdr*)pVh + 1);
        if (progIdx != 0)
        {
            pVh_prog[progIdx - 1].mvol = vol;
        }
        else
        {
            ((VabHdr*)pVh)->mvol = vol;
        }
    }
    if (pan != 0)
    {
        pVh_prog = (ProgAtr*)((VabHdr*)pVh + 1);
        if (progIdx != 0)
        {
            pVh_prog[progIdx - 1].mpan = pan - 1;
        }
        else
        {
            ((VabHdr*)pVh)->pan = pan - 1;
        }
    }
    return;
}
