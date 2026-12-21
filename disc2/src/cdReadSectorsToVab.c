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

extern CD gCd;
#define Cd gCd
extern fpos gCdFileLocTable[];
#define floc gCdFileLocTable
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

VOID cdFlushCommandQueue(VOID);
VOID cdIntToPos(ULONG sector, DslLOC* pLoc);
VOID cdSetReadyCallback(VOID (*cb)(UCHAR, UCHAR*));
VOID cdSetSyncCallback(VOID (*cb)(UCHAR, UCHAR*));
LONG CdIssueCommand(LONG cmd, VOID* arg1, VOID* arg2, LONG arg3);
LONG cdSync(VOID);
ULONG cdStatus(VOID);
VOID cdRingReadyCallback(UCHAR intr, UCHAR* result);
VOID cdRingSyncCallback(UCHAR intr, UCHAR* result);
SHORT ssVabTransCompleted(LONG immediate);
SHORT ssVabTransBodyPartly(UCHAR* p, USHORT size, SHORT vab_id);
VOID EnterCriticalSection(VOID);
VOID func_8009568C(ULONG a, LONG b);
VOID ExitCriticalSection(VOID);
VOID taskSleep(LONG t);

/**
 * Streams a CD file into a ring buffer and transfers its sectors to the SPU as VAB body data.
 * Retries on CD read/checksum errors and returns total bytes read, or 0xFFFFFFFF on SPU transfer failure.
 */
ULONG cdReadSectorsToVab(ULONG fileNo, ULONG mode, ULONG* buffer, ULONG vabId, UCHAR* name)
{
    static UCHAR cdmode = DslModeSpeed | DslModeSize1;      // DslSetmode argument
    INT i;                  // ring slot index, then the SsVabTransBodyPartly result
    CD* cd = &Cd;
    ULONG startMode;         // mode as passed in, restored on each retry

    startMode = mode;

retry:

    {
        if (startMode == CD_STREAM_FILE)
        {
            cd->Fsum = floc[fileNo].sum;
            cd->Fsize = floc[fileNo].size;
            cd->Fsector = DiscLBA0(floc[fileNo]);
        }

        for (i = 0; i < CD_RING_BUFFERS; i++)
        {
            cd->Ring_status[i] = CD_RING_EMPTY;
            cd->Ring_size[i] = 0;
        }

#ifndef LOCALE_JA_JP
        Cd_wait_busy = 0;
#endif
        cd->Cd_rtn_no = CD_RTN_BUSY;
        cd->Type = CD_TYPE_RING;
        cd->Fno = (USHORT)fileNo;
        cd->Buff_adr = buffer;
        cd->Fsector_read = 0;
        cd->Fsize_read = 0;
        cd->Limit_break = 0;
        cd->Sum_cnt = 0;
        cd->Sum = 0;
        cd->Write_ctr = 0;
        cd->Read_ctr = 0;
        cd->First_flg = 0;
        cd->Time_ctr = 0;
        cd->Fsector_num = (USHORT)((cd->Fsize + CD_SECTOR - 1) / CD_SECTOR);
        cd->Current_sector = cd->Fsector;
        cd->Fsize_now = cd->Fsize;

        cdFlushCommandQueue();
        cdIntToPos(cd->Current_sector, &Cd.Fpos);
        cdSetReadyCallback(cdRingReadyCallback);

        while (CdIssueCommand(DslPause, NULL, NULL, -1) == 0);
        while (CdIssueCommand(DslSetmode, &cdmode, NULL, -1) == 0);
        while (CdIssueCommand(DslSeekL, &Cd.Fpos.minute, NULL, -1) == 0);

        cdSetSyncCallback(cdRingSyncCallback);

        while (CdIssueCommand(DslReadN, &Cd.Fpos.minute, NULL, -1) == 0);

        while (1)
        {
            if (cdSync() == DslReady)
            {
                if ((cdStatus() & DslStatRead) == 0)
                {
                    cd->Cd_rtn_no = CD_RTN_ERR_STOPPED;
                }
                else if (cd->Fsize_now == 0 && cd->Fsector_num == 0)
                {
                    if (Cd.Sum == Cd.Fsum)
                    {
                        cd->Cd_rtn_no = CD_RTN_DONE;
                    }
                    else
                    {
                        cd->Cd_rtn_no = CD_RTN_ERR_SUM;
                    }

                    cd->Limit_break = 0;

                    while (CdIssueCommand(DslPause, NULL, NULL, -1) == 0);
                }
            }

            while (cd->Ring_status[cd->Write_ctr] != CD_RING_EMPTY)
            {
                if (cd->First_flg != 0)
                {
#ifdef LOCALE_JA_JP
                    while (ssVabTransCompleted(SS_IMEDIATE) == 0);
#else
                    Cd_wait_busy = 0;

                    while (ssVabTransCompleted(SS_IMEDIATE) == 0)
                    {
                        if (Cd_wait_busy++ > 3000)
                        {
                            EnterCriticalSection();
                            func_8009568C(HwSPU, EvSpCOMP);
                            ExitCriticalSection();
                        }
                    }
#endif
                }
                else
                {
                    cd->First_flg = 1;
                }

                i = (SHORT)ssVabTransBodyPartly((UCHAR*)(cd->Buff_adr + cd->Write_ctr * SECTOR_SIZE), cd->Ring_size[cd->Write_ctr], (SHORT)vabId);

                if (i == (LONG)vabId)
                {
#ifdef LOCALE_JA_JP
                    while (ssVabTransCompleted(SS_IMEDIATE) == 0);
#else
                    Cd_wait_busy = 0;

                    while (ssVabTransCompleted(SS_IMEDIATE) == 0)
                    {
                        if (Cd_wait_busy++ > 3000)
                        {
                            EnterCriticalSection();
                            func_8009568C(HwSPU, EvSpCOMP);
                            ExitCriticalSection();
                        }
                    }
#endif
                }

                if (i == -1)
                {
                    goto spu_error;
                }

                cd->Ring_status[cd->Write_ctr] = CD_RING_EMPTY;
                cd->Write_ctr++;
                if (cd->Write_ctr == CD_RING_BUFFERS)
                {
                    cd->Write_ctr = 0;
                }
            }

            taskSleep(1);

            if (cd->Cd_rtn_no > CD_RTN_BUSY)
            {
                goto retry;
            }

            if (cd->Cd_rtn_no == CD_RTN_DONE)
            {
                return cd->Fsize_read;
            }
        }
    }

spu_error:

    cdSetReadyCallback(NULL);
    cdSetSyncCallback(NULL);

    while (ssVabTransCompleted(SS_IMEDIATE) == 0);

    taskSleep(30);

    cd->Cd_rtn_no = CD_RTN_DONE;

    return 0xFFFFFFFF;
}
