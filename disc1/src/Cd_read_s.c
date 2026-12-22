typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;
typedef void (*CODE_PTR)();

typedef struct { UCHAR minute, second, sector, pad; } DslLOC;
typedef struct { UCHAR m[4]; } DslFILTER;
typedef struct { UCHAR m[4]; } DslATV;
typedef struct fpos
{
    ULONG size;
    USHORT sector;
    UCHAR sec_high;
    UCHAR sum;
} fpos;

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
    DslATV Cdvol;
    ULONG Vol;
    ULONG* Buff_adr;
    UCHAR Read_ctr;
    UCHAR Write_ctr;
    UCHAR First_flg;
    UCHAR Stereo_flg;
    UCHAR Ring_status[12];
    USHORT Ring_size[12];
} CD;

extern CD gCdWork;
#define Cd gCdWork
extern fpos gCdFileInfoTable[];
#define floc gCdFileInfoTable
extern ULONG gCdWaitBusy;
#define Cd_wait_busy gCdWaitBusy

#define CD_SECTOR 2048
#define SECTOR_SIZE 512
#define CD_RING_BUFFERS 12
#define CD_RING_EMPTY 0
#define CD_RTN_DONE 0
#define CD_RTN_BUSY 1
#define CD_RTN_ERR_SUM 4
#define CD_RTN_ERR_STOPPED 6
#define CD_TYPE_RING 2
#define CD_STREAM_FILE 0
#define DslPause 9
#define DslSetmode 14
#define DslSeekL 21
#define DslReadN 6
#define DslReady 1
#define DslStatRead 0x20
#define DslModeSpeed 0x20
#define DslModeSize1 0x80
#define SS_IMEDIATE 0
#define HwSPU 0xF0000009
#define EvSpCOMP 0x20
#define DiscLBA0(f) (((f).sec_high << 16) + (f).sector)

VOID dsCQInit(VOID);
VOID framesToTimecode(ULONG sector, DslLOC* pLoc);
VOID setDsCommandHook(VOID (*cb)(UCHAR, UCHAR*));
VOID setDsEventHook(VOID (*cb)(UCHAR, UCHAR*));
LONG dsCQEnqueue(LONG cmd, VOID* arg1, VOID* arg2, LONG arg3);
LONG cdGetReadStatus(VOID);
ULONG getCdDriveStatus(VOID);
VOID CdSyncCallback(UCHAR intr, UCHAR* result);
VOID cdReadCallback(UCHAR intr, UCHAR* result);
SHORT vabWaitTransferComplete(LONG immediate);
SHORT SsVabTransBodyPartly(UCHAR* p, USHORT size, SHORT vab_id);
VOID EnterCriticalSection(VOID);
VOID deliverEvent(ULONG a, LONG b);
VOID ExitCriticalSection(VOID);
VOID TaskSleep(LONG t);

/**
 * Streams a CD file into memory and feeds it to the SPU as VAB body data. It loads the file's
 * location/size, fills a 12-slot ring buffer from the CD, transfers each chunk with the VAB body
 * routine (retrying on CD errors), and returns the bytes read, or -1 if the SPU transfer fails.
 */
ULONG Cd_read_s(ULONG File_no, ULONG Mode, ULONG* Address, ULONG Vab_id, UCHAR* Mess)
{
    static UCHAR cdmode = DslModeSpeed | DslModeSize1;      // DslSetmode argument
    INT i;                  // ring slot index, then the SsVabTransBodyPartly result
    CD* pCd = &Cd;
    ULONG Old_mode;         // Mode as passed in, restored on each retry

    Old_mode = Mode;

retry:

    {
        if (Old_mode == CD_STREAM_FILE)
        {
            pCd->Fsum = floc[File_no].sum;
            pCd->Fsize = floc[File_no].size;
            pCd->Fsector = DiscLBA0(floc[File_no]);
        }

        for (i = 0; i < CD_RING_BUFFERS; i++)
        {
            pCd->Ring_status[i] = CD_RING_EMPTY;
            pCd->Ring_size[i] = 0;
        }

#ifndef LOCALE_JA_JP
        Cd_wait_busy = 0;
#endif
        pCd->Cd_rtn_no = CD_RTN_BUSY;
        pCd->Type = CD_TYPE_RING;
        pCd->Fno = (USHORT)File_no;
        pCd->Buff_adr = Address;
        pCd->Fsector_read = 0;
        pCd->Fsize_read = 0;
        pCd->Limit_break = 0;
        pCd->Sum_cnt = 0;
        pCd->Sum = 0;
        pCd->Write_ctr = 0;
        pCd->Read_ctr = 0;
        pCd->First_flg = 0;
        pCd->Time_ctr = 0;
        pCd->Fsector_num = (USHORT)((pCd->Fsize + CD_SECTOR - 1) / CD_SECTOR);
        pCd->Current_sector = pCd->Fsector;
        pCd->Fsize_now = pCd->Fsize;

        dsCQInit();
        framesToTimecode(pCd->Current_sector, &Cd.Fpos);
        setDsCommandHook(CdSyncCallback);

        while (dsCQEnqueue(DslPause, NULL, NULL, -1) == 0);
        while (dsCQEnqueue(DslSetmode, &cdmode, NULL, -1) == 0);
        while (dsCQEnqueue(DslSeekL, &Cd.Fpos.minute, NULL, -1) == 0);

        setDsEventHook(cdReadCallback);

        while (dsCQEnqueue(DslReadN, &Cd.Fpos.minute, NULL, -1) == 0);

        while (1)
        {
            if (cdGetReadStatus() == DslReady)
            {
                if ((getCdDriveStatus() & DslStatRead) == 0)
                {
                    pCd->Cd_rtn_no = CD_RTN_ERR_STOPPED;
                }
                else if (pCd->Fsize_now == 0 && pCd->Fsector_num == 0)
                {
                    if (Cd.Sum == Cd.Fsum)
                    {
                        pCd->Cd_rtn_no = CD_RTN_DONE;
                    }
                    else
                    {
                        pCd->Cd_rtn_no = CD_RTN_ERR_SUM;
                    }

                    pCd->Limit_break = 0;

                    while (dsCQEnqueue(DslPause, NULL, NULL, -1) == 0);
                }
            }

            while (pCd->Ring_status[pCd->Write_ctr] != CD_RING_EMPTY)
            {
                if (pCd->First_flg != 0)
                {
#ifdef LOCALE_JA_JP
                    while (vabWaitTransferComplete(SS_IMEDIATE) == 0);
#else
                    Cd_wait_busy = 0;

                    while (vabWaitTransferComplete(SS_IMEDIATE) == 0)
                    {
                        if (Cd_wait_busy++ > 3000)
                        {
                            EnterCriticalSection();
                            deliverEvent(HwSPU, EvSpCOMP);
                            ExitCriticalSection();
                        }
                    }
#endif
                }
                else
                {
                    pCd->First_flg = 1;
                }

                i = (SHORT)SsVabTransBodyPartly((UCHAR*)(pCd->Buff_adr + pCd->Write_ctr * SECTOR_SIZE), pCd->Ring_size[pCd->Write_ctr], (SHORT)Vab_id);

                if (i == (LONG)Vab_id)
                {
#ifdef LOCALE_JA_JP
                    while (vabWaitTransferComplete(SS_IMEDIATE) == 0);
#else
                    Cd_wait_busy = 0;

                    while (vabWaitTransferComplete(SS_IMEDIATE) == 0)
                    {
                        if (Cd_wait_busy++ > 3000)
                        {
                            EnterCriticalSection();
                            deliverEvent(HwSPU, EvSpCOMP);
                            ExitCriticalSection();
                        }
                    }
#endif
                }

                if (i == -1)
                {
                    goto spu_error;
                }

                pCd->Ring_status[pCd->Write_ctr] = CD_RING_EMPTY;
                pCd->Write_ctr++;
                if (pCd->Write_ctr == CD_RING_BUFFERS)
                {
                    pCd->Write_ctr = 0;
                }
            }

            TaskSleep(1);

            if (pCd->Cd_rtn_no > CD_RTN_BUSY)
            {
                goto retry;
            }

            if (pCd->Cd_rtn_no == CD_RTN_DONE)
            {
                return pCd->Fsize_read;
            }
        }
    }

spu_error:

    setDsCommandHook(NULL);
    setDsEventHook(NULL);

    while (vabWaitTransferComplete(SS_IMEDIATE) == 0);

    TaskSleep(30);

    pCd->Cd_rtn_no = CD_RTN_DONE;

    return 0xFFFFFFFF;
}
