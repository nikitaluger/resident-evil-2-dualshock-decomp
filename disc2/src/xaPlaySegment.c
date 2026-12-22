/* identical to xaPlaySegment in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
#define VOID void
typedef unsigned int BOOL;
typedef struct { UCHAR minute; UCHAR second; UCHAR sector; UCHAR pad; } DslLOC;
typedef struct { UCHAR file; UCHAR chan; UCHAR pad[6]; } DslFILTER;
typedef struct CD
{
    UCHAR Cd_rtn_no;
    UCHAR Xa_rtn_no;
    UCHAR Check_sum_flg;
    UCHAR Type;
    DslLOC Fpos;
    ULONG Fsize;
    ULONG Fsize_now;
    ULONG Fsize_read;
    ULONG Fsector;
    USHORT Fsector_num;
    USHORT Fsector_read;
    USHORT Fno;
    UCHAR Fsum;
    UCHAR Sum;
    ULONG Sum_cnt;
    ULONG Start_sector;
    ULONG Current_sector;
    ULONG End_sector;
    ULONG* Read_adr;
    UCHAR Use_mode;
    UCHAR Limit_break;
    UCHAR Time_ctr;
    UCHAR Status;
    UCHAR Result[12];
    UCHAR Param[4];
    UCHAR Work_buf[2048];
    DslFILTER Filter;
} CD;
extern CD gCd;
#define Cd gCd
extern SHORT D_80010818[10];
#define Xa_no D_80010818
extern USHORT gXaSegTable[][3];
#define Xa_sector00 gXaSegTable
extern USHORT gXaSectorTable8[][3];
#define Xa_sector08 gXaSectorTable8
extern UCHAR gCdModeTable[];
#define cdmode gCdModeTable[1]
typedef struct SAVE_DATA
{
    SHORT Stage_no;
    USHORT pad;
    SHORT Cut_no;
} SAVE_DATA;
typedef struct GLOBAL
{
    UCHAR pad0[0x235C];
    USHORT* pXa_sector;
    UCHAR pad1[0x39F0 - 0x2360];
    ULONG Status_flg;
    UCHAR pad2[0x8634 - 0x39F4];
    SAVE_DATA SaveData;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
typedef struct { USHORT no[9]; } XA_NO_COPY;
typedef struct fpos { ULONG size; USHORT sector; UCHAR sec_high; UCHAR sum; } fpos;
extern fpos gCdFileLocTable[];
#define floc gCdFileLocTable
#define XA_MODE_STAGE 0
#define XA_SEG_CHAN 0
#define XA_SEG_START 1
#define XA_SEG_LEN 2
#define XA_SEG_WORDS 3
#define XA_SEG_UNIT 16
#define XA_END_MARGIN 30
#define XA_RTN_INIT 1
#define CD_TYPE_XA 0
#define CD_STATUS_FAIL 0
#define CD_USE_XA 1
#define CD_RAMP_UP 1
#define STAGE_8 7
#define STAT_VOICE_OVER 0x20
#define DiscLBA0(f) (((f).sec_high << 16) + (f).sector)
#define DslPause 9
#define DslSetfilter 0xD
#define DslSetmode 0xE
#define DslSeekL 0x15
#define DslReadS 0x1B
#define SS_SERIAL_A 0
#define SS_MIX 0
#define SS_SON 1
INT CdIssueCommand(INT, UCHAR*, UCHAR*, INT);
VOID cdIntToPos(ULONG, DslLOC*);
VOID setSpuCdExtReverbMix(INT, INT, INT);
VOID fadeCdVolume(ULONG);
VOID cdFlushCommandQueue(VOID);
VOID cdSetReadyCallback(VOID (*)(UCHAR, UCHAR*));
VOID xaPlayCommandCallback(UCHAR, UCHAR*);
/**
 * Starts XA audio playback for one segment of the current stage's XA file: picks the file and segment
 * table for the stage, computes the start and end sectors, sets the CD-XA filter and mode, seeks to
 * the first sector and starts reading. The ready callback is swapped to the XA handler first.
 */
VOID xaPlaySegment(ULONG mode, ULONG no)
{
    ULONG file_no;                  // floc[] index of the XA file
    USHORT* pwd;                    // {channel, start, length} entry of segment 'no'
    XA_NO_COPY Xa_file;             // copy of the first 9 entries of Xa_no
    CD* pCd = &Cd;

    Xa_file = *(XA_NO_COPY*)Xa_no;

    if (mode != XA_MODE_STAGE)
    {
        pwd = Xa_sector00[0];
        file_no = Xa_file.no[0];
    }
    else
    {
        file_no = Xa_file.no[G.SaveData.Stage_no + 1];
        pwd = G.pXa_sector;

        if (G.SaveData.Stage_no == STAGE_8)
        {
            pwd = Xa_sector08[0];
            file_no = Xa_file.no[STAGE_8 + 1];
        }
    }

    pwd += no * XA_SEG_WORDS;

    pCd->Filter.file = 1;
    pCd->Filter.chan = (UCHAR)pwd[XA_SEG_CHAN];

    pCd->Start_sector = DiscLBA0(floc[file_no]);
    pCd->End_sector = pCd->Start_sector;

    pCd->Start_sector += (ULONG)pwd[XA_SEG_START] * XA_SEG_UNIT + pwd[XA_SEG_CHAN];
    pCd->End_sector += ((ULONG)pwd[XA_SEG_START] + pwd[XA_SEG_LEN]) * XA_SEG_UNIT + pwd[XA_SEG_CHAN] - XA_END_MARGIN;

    Cd.Current_sector = pCd->Start_sector;
    cdIntToPos(Cd.Start_sector, &Cd.Fpos);

    setSpuCdExtReverbMix(SS_SERIAL_A, SS_MIX, SS_SON);

    pCd->Xa_rtn_no = XA_RTN_INIT;
    pCd->Limit_break = 0;
    pCd->Type = CD_TYPE_XA;
    Cd.Status = CD_STATUS_FAIL;
    pCd->Use_mode = CD_USE_XA;

    fadeCdVolume(CD_RAMP_UP);

    G.Status_flg |= STAT_VOICE_OVER;

    cdFlushCommandQueue();
    cdSetReadyCallback(xaPlayCommandCallback);

    while (CdIssueCommand(DslPause, NULL, NULL, -1) == 0);
    while (CdIssueCommand(DslSetfilter, &Cd.Filter.file, NULL, -1) == 0);
    while (CdIssueCommand(DslSetmode, &cdmode, NULL, -1) == 0);
    while (CdIssueCommand(DslSeekL, &Cd.Fpos.minute, NULL, -1) == 0);
    while (CdIssueCommand(DslReadS, &Cd.Fpos.minute, NULL, -1) == 0);
}
