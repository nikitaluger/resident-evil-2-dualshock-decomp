#define Vab_id gVabId
/* identical to func_8005A97C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

typedef struct { USHORT left; USHORT right; } SndVolume;
typedef struct SEQCTR { UCHAR Flg; UCHAR Ctrl; SCHAR Seq_no; SCHAR Vab_id; SndVolume Vol; } SEQCTR;
typedef struct BGMCTR { UCHAR Main; UCHAR Sub; } BGMCTR;
typedef struct VabHdr {
    LONG form, ver, id;
    ULONG fsize;
    USHORT reserved0, ps, ts, vs;
    UCHAR mvol, pan, attr1, attr2;
    ULONG reserved1;
} VabHdr;
typedef struct GLOBAL {
    UCHAR pad0[0x2144];
    UCHAR* pFree_work;
    UCHAR pad1[0x398C - 0x2148];
    ULONG System_flg;
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern SEQCTR gSeqCounter[3];
extern SCHAR gVabId[7];
extern ULONG* gVabHeadTable[8];
extern USHORT gMainBgmTable[64];
extern BGMCTR* gBgmCtrl;
extern ULONG gMainVabBodySize;
extern ULONG gSndCdOn;
extern UCHAR gBgmVolume;
extern ULONG gCdWatchdogCount;

#define BGM_MAIN_VH_BUF ((UCHAR*)0x801F2E00)
#define VAB_BGM_MAIN 5
#define VAB_BGM_SUB 6
#define SYS_DEMO_MODE (1UL << 13)
#define CD_READ_TASK 1
#define SPU_TRANSFER_BY_DMA 0
#define SS_IMEDIATE 0
#define SSPLAY_PAUSE 0
#define SND_HAS_CD_ON 1
#define SysFlag(mask) (G.System_flg & (mask))

extern VOID taskSleep(ULONG);
#define Task_sleep taskSleep
extern VOID spuSetTransferMode(INT);
#define SpuSetTransferMode spuSetTransferMode
extern SHORT isSeqTrackPlaying(SHORT, SHORT);
#define SsIsEos isSeqTrackPlaying
extern VOID stopSeqPlayback(SHORT);
#define SsSeqStop stopSeqPlayback
extern VOID resetSeqChannel(SHORT);
#define SsSeqClose resetSeqChannel
extern VOID releaseVabSlot(SHORT);
#define SsVabClose releaseVabSlot
extern ULONG cdReadSectors(ULONG, ULONG*, ULONG, UCHAR*);
extern VOID memCopyBytes(VOID*, VOID*, LONG);
extern SHORT ssVabTransCompleted(SHORT);
#define SsVabTransCompleted ssVabTransCompleted
extern SHORT ssVabOpenHeadSticky(UCHAR*, SHORT, ULONG);
#define SsVabOpenHeadSticky ssVabOpenHeadSticky
extern VOID closeVabSlot(INT, INT);
extern SHORT ssVabTransBody(UCHAR*, SHORT);
#define SsVabTransBody ssVabTransBody
extern VOID cdWatchdog(VOID);
extern SHORT SsSeqOpen(ULONG*, SHORT);
#define SsSeqOpen SsSeqOpen
extern VOID func_8007CB10(SHORT, SHORT, SHORT);
#define SsSeqPlay func_8007CB10
extern VOID func_8007EFD0(SHORT, SHORT, SHORT);
#define SsSeqSetVol func_8007EFD0

/**
 * Loads the selected main BGM track from CD into the VAB/sequence buffers and starts playback.
 * Retries VAB open/transfer on failure and returns -1 on fatal load errors (0 on success).
 */
LONG loadMainBgm(VOID)
{
    register UCHAR* pDatam;  // cursor into the loaded BGM file, stepping back over the footer
    register UCHAR* pDatam2; // 16-byte aligned start of the loaded file
    register UCHAR* pVhm;    // VAB header in the VH buffer
    register UCHAR* pVbm;    // VAB body in the loaded file
    register ULONG* pSeqm;   // sequence data in the VH buffer
    register ULONG Size;     // Cd_read size (0xFFFFFFFF = failed)
    register ULONG Retry;    // header open failures, gives up at 8
    register ULONG Retry2;   // body transfer failures, gives up at 8
    USHORT vol16;            // sequence volume scaled by Volume_Bgm

    if (!SysFlag(SYS_DEMO_MODE))
    {
#ifdef SND_HAS_CD_ON
        gSndCdOn = 1;
#endif
        Retry = 0;
        Retry2 = 0;
main_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
        gMainVabBodySize = 0;
        if (-1 < (SCHAR)gSeqCounter[0].Seq_no)
        {
            if (gSeqCounter[0].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)gSeqCounter[0].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)gSeqCounter[0].Seq_no);
                }
                gSeqCounter[0].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)gSeqCounter[0].Seq_no);
            gSeqCounter[0].Seq_no = -1;
        }
        if ((SCHAR)gVabId[VAB_BGM_MAIN] != -1)
        {
            SsVabClose((SHORT)(SCHAR)gVabId[VAB_BGM_MAIN]);
            *((SCHAR*)&gVabId[VAB_BGM_MAIN]) = -1;
        }
        if (gBgmCtrl->Main == 0xFF) return -1;
        if (-1 < (SCHAR)gSeqCounter[1].Seq_no)
        {
            if (gSeqCounter[1].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)gSeqCounter[1].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)gSeqCounter[1].Seq_no);
                }
                gSeqCounter[1].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)gSeqCounter[1].Seq_no);
            gSeqCounter[1].Seq_no = -1;
        }
        if (-1 < (SCHAR)gSeqCounter[2].Seq_no)
        {
            if (gSeqCounter[2].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)gSeqCounter[2].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)gSeqCounter[2].Seq_no);
                }
                gSeqCounter[2].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)gSeqCounter[2].Seq_no);
            gSeqCounter[2].Seq_no = -1;
        }
        if ((SCHAR)gVabId[VAB_BGM_SUB] != -1)
        {
            SsVabClose((SHORT)(SCHAR)gVabId[VAB_BGM_SUB]);
            *((SCHAR*)&gVabId[VAB_BGM_SUB]) = -1;
        }
        pDatam = G.pFree_work;
        pDatam += 0x10;
        pDatam2 = (UCHAR*)((UINT)pDatam & 0xFFFFFFF0);
        Size = cdReadSectors((UINT)((USHORT*)gMainBgmTable)[gBgmCtrl->Main & 0x3F], (ULONG*)pDatam2, CD_READ_TASK, (UCHAR*)"              MAIN BGM");
        if (Size == 0xFFFFFFFF) return -1;
        pDatam = pDatam2 + Size;
        pDatam -= 4;
        pSeqm = (ULONG*)BGM_MAIN_VH_BUF;
        pSeqm = (ULONG*)(*(ULONG*)pDatam + (ULONG)pSeqm);
        pDatam -= 4;
        pVhm = BGM_MAIN_VH_BUF;
        pVhm = (UCHAR*)(*(ULONG*)pDatam + (ULONG)pVhm);
        gVabHeadTable[VAB_BGM_MAIN] = (ULONG*)pVhm;
        pDatam -= 4;
        pVbm = pDatam2;
        pVbm += *(ULONG*)pDatam;
        memCopyBytes(BGM_MAIN_VH_BUF, pDatam2, *(ULONG*)pDatam);
        gMainVabBodySize = ((VabHdr*)gVabHeadTable[VAB_BGM_MAIN])->fsize;
        gMainVabBodySize -= 0xA20 + ((UINT)((VabHdr*)gVabHeadTable[VAB_BGM_MAIN])->ps << 9);
        if (gMainVabBodySize > 0x38800)
        {
            gMainVabBodySize = 0x96;
            do
            {
                Task_sleep(1);
                gMainVabBodySize--;
            } while (gMainVabBodySize != 0);
            return -1;
        }
        do
        {
            Task_sleep(1);
        } while (SsVabTransCompleted(SS_IMEDIATE) == 0);
        gVabId[VAB_BGM_MAIN] = (CHAR)SsVabOpenHeadSticky(pVhm, VAB_BGM_MAIN, 0x42FC0);
        if ((SCHAR)gVabId[VAB_BGM_MAIN] == -1)
        {
            Retry++;
            closeVabSlot(5, 0);
            if (Retry == 8) goto main_bgm_giveup;
            goto main_bgm_retry;
        }
        Retry = 0;
        if (SsVabTransBody(pVbm, (SHORT)(SCHAR)gVabId[VAB_BGM_MAIN]) == -1)
        {
            Retry2++;
            closeVabSlot((INT)(SCHAR)gVabId[VAB_BGM_MAIN], 0x42FC0);
            if (Retry2 != 8) goto main_bgm_retry;
main_bgm_giveup:
            Task_sleep(1);
            return;    // return value undefined; callers test only for 0
        }
#ifndef LOCALE_JA_JP
        gCdWatchdogCount = 0;
#endif
        while (SsVabTransCompleted(SS_IMEDIATE) == 0)
        {
#ifndef LOCALE_JA_JP
            cdWatchdog();
#endif
            Task_sleep(1);
        }
        gSeqCounter[0].Seq_no = (CHAR)SsSeqOpen(pSeqm, (SHORT)(SCHAR)gVabId[VAB_BGM_MAIN]);
        if (-1 < (SCHAR)gSeqCounter[0].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)gSeqCounter[0].Seq_no, SSPLAY_PAUSE, 1);
            vol16 = (USHORT)
                    ((((INT)gSeqCounter[0].Vol.left * (INT)gBgmVolume) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)gSeqCounter[0].Seq_no, vol16, vol16);
        }
        gSeqCounter[0].Flg = 0;
        Task_sleep(1);
#ifdef SND_HAS_CD_ON
        gSndCdOn = 0;
#endif
        return 0;
    }
}
