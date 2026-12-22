/* identical to func_8005B6F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
#define SysFlag(mask) (gSysFlag & (mask))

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

extern ULONG gSysFlag;
extern SEQCTR gSeqCounter[3];
#define Seq_ctr gSeqCounter
extern UCHAR gBgmVolume;
#define Volume_Bgm gBgmVolume
extern ULONG* gVabHeadTable[8];
#define pVh_tbl gVabHeadTable

void setSeqVolume(SHORT, SHORT, SHORT);
void seqTrackPlay(SHORT, LONG, SHORT);
void seqTrackStartPlay(SHORT);
void stopSeqPlayback(SHORT);
void pauseSeqTrack(SHORT);
void seqTrackFadeOut(SHORT, LONG, LONG);
SHORT isSeqTrackPlaying(SHORT, LONG);

/**
 * Executes a packed BGM command on a sequence channel (start/stop/restart/pause/fadeout) and
 * optionally updates the VAB program or main volume/pan fields.
 */
VOID bgmControl(ULONG code)
{
    USHORT vol16;
    UCHAR ch;
    UCHAR cmd;
    UCHAR idx;
    UCHAR vol;
    UCHAR pan;
    ULONG* pVh;
    ProgAtr* pVh_prog;

    if (SysFlag(SYS_DEMO_MODE))
    {
        return;
    }
    ch = code >> BGM_CH_SFT;
    cmd = code >> BGM_OP_SFT & 0xF;
    idx = code >> BGM_PROG_SFT;
    vol = code >> BGM_VOL_SFT;
    pan = code;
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
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        setSeqVolume(Seq_ctr[ch].Seq_no, vol16, vol16);
        seqTrackPlay(Seq_ctr[ch].Seq_no, SSPLAY_PLAY, 1);
        Seq_ctr[ch].Flg = 1;
        break;
    case BGM_STOP:
        if (Seq_ctr[ch].Flg == 0)
        {
            break;
        }
        if (isSeqTrackPlaying(Seq_ctr[ch].Seq_no, 0) != 0)
        {
            setSeqVolume(Seq_ctr[ch].Seq_no, 0, 0);
            stopSeqPlayback(Seq_ctr[ch].Seq_no);
        }
        Seq_ctr[ch].Flg = 2;
        break;
    case BGM_RESTART:
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        setSeqVolume(Seq_ctr[ch].Seq_no, vol16, vol16);
        seqTrackStartPlay(Seq_ctr[ch].Seq_no);
        Seq_ctr[ch].Flg = 1;
        break;
    case BGM_PAUSE:
        setSeqVolume(Seq_ctr[ch].Seq_no, 0, 0);
        pauseSeqTrack(Seq_ctr[ch].Seq_no);
        Seq_ctr[ch].Flg = 4;
        break;
    case BGM_FADEOUT:
        seqTrackFadeOut(Seq_ctr[ch].Seq_no, 127, 90);
        Seq_ctr[ch].Flg = 50;
    }
    if (vol != 0)
    {
        vol--;
        pVh_prog = (ProgAtr*)((VabHdr*)pVh + 1);
        if (idx != 0)
        {
            pVh_prog[idx - 1].mvol = vol;
        }
        else
        {
            ((VabHdr*)pVh)->mvol = vol;
        }
    }
    if (pan != 0)
    {
        pVh_prog = (ProgAtr*)((VabHdr*)pVh + 1);
        if (idx != 0)
        {
            pVh_prog[idx - 1].mpan = pan - 1;
        }
        else
        {
            ((VabHdr*)pVh)->pan = pan - 1;
        }
    }
    return;
}
