/* identical to func_8005AE50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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
#define Seq_ctr gSeqCounter
extern SCHAR gVabId[7];
#define Vab_id gVabId
extern ULONG* gVabHeadTable[8];
#define pVh_tbl gVabHeadTable
extern USHORT D_800A8168[64];
#define Main_bgm D_800A8168
extern USHORT gSubBgmFileTbl[64];
#define Sub_bgm gSubBgmFileTbl
extern BGMCTR* gBgmCtrl;
#define pBgm gBgmCtrl
extern ULONG gMainVabBodySize;
#define MainVbSize gMainVabBodySize
extern ULONG gSndCdOn;
#define Snd_cd_on gSndCdOn
extern UCHAR gBgmVolume;
#define Volume_Bgm gBgmVolume
extern ULONG gCdWatchdogCount;
#define Cd_watchdog_cnt gCdWatchdogCount

#define BGM_SUB_VH_BUF ((UCHAR*)0x801ECE00)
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
#define Cd_read cdReadSectors
extern VOID memCopyBytes(VOID*, VOID*, LONG);
#define Memcpy memCopyBytes
extern SHORT ssVabTransCompleted(SHORT);
#define SsVabTransCompleted ssVabTransCompleted
extern SHORT ssVabOpenHeadSticky(UCHAR*, SHORT, ULONG);
#define SsVabOpenHeadSticky ssVabOpenHeadSticky
extern VOID closeVabSlot(INT, INT);
#define Snd_vab_close closeVabSlot
extern SHORT ssVabTransBody(UCHAR*, SHORT);
#define SsVabTransBody ssVabTransBody
extern VOID cdWatchdog(VOID);
#define Snd_cd_watchdog cdWatchdog
extern SHORT SsSeqOpen(ULONG*, SHORT);
#define SsSeqOpen SsSeqOpen
extern VOID seqTrackPlay(SHORT, SHORT, SHORT);
#define SsSeqPlay seqTrackPlay
extern VOID setSeqVolume(SHORT, SHORT, SHORT);
#define SsSeqSetVol setSeqVolume

/**
 * Loads the sub BGM track selected by gBgmCtrl->Sub: reads its file from CD
 * into the work buffer, opens the VAB header and body in SPU RAM after the
 * main VAB, and starts the two sub sequences paused at the configured volume.
 * Retries the VAB open/body transfer up to 8 times; returns 0 on success,
 * -1 when the track is missing or the VAB would overflow SPU RAM.
 */
LONG loadSubBgm(VOID)
{
    register UCHAR* pFooter; // cursor into the loaded BGM file, stepping back over the footer
    register UCHAR* pBuf;    // 16-byte aligned start of the loaded file
    register UCHAR* pVabHdr;  // VAB header in the VH buffer
    register UCHAR* pVabBody; // VAB body in the loaded file
    register ULONG* pSeq0;   // first sequence (Seq_ctr[1]) in the VH buffer
    register ULONG* pSeq1;   // second sequence (Seq_ctr[2]) in the VH buffer
    register ULONG readSize; // Cd_read size (0xFFFFFFFF = failed)
    register ULONG openRetries; // header open failures, gives up at 8
    register ULONG bodyRetries; // body transfer failures, gives up at 8
    register ULONG spuAddr;  // SPU address of the sub VAB; first the VAB size for the overflow test
    USHORT seqVolume;        // sequence volume scaled by Volume_Bgm

    if (!SysFlag(SYS_DEMO_MODE))
    {
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 1;
#endif
        openRetries = 0;
        bodyRetries = 0;
sub_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            if (Seq_ctr[1].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
                }
                Seq_ctr[1].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
            Seq_ctr[1].Seq_no = -1;
        }
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            if (Seq_ctr[2].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
                }
                Seq_ctr[2].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
            Seq_ctr[2].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[VAB_BGM_SUB] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
            *((SCHAR*)&Vab_id[VAB_BGM_SUB]) = -1;
        }
        if (pBgm->Sub == 0xFF) return -1;
        pFooter = G.pFree_work;
        pFooter += 0x10;
        pBuf = (UCHAR*)((UINT)pFooter & 0xFFFFFFF0);
        readSize = Cd_read((UINT)((USHORT*)Sub_bgm)[pBgm->Sub & 0x3F], (ULONG*)pBuf, CD_READ_TASK, (UCHAR*)"              SUB BGM");
        if (readSize == 0xFFFFFFFF) return -1;
        pFooter = pBuf + readSize;
        pSeq0 = (ULONG*)BGM_SUB_VH_BUF;
        pFooter -= 8;
        pSeq1 = (ULONG*)BGM_SUB_VH_BUF;
        pSeq1 = (ULONG*)(*(ULONG*)pFooter + (ULONG)pSeq1);
        pFooter -= 4;
        pVabHdr = (UCHAR*)(*(ULONG*)pFooter + (ULONG)pSeq0);
        pVh_tbl[VAB_BGM_SUB] = (ULONG*)pVabHdr;
        pFooter -= 4;
        pVabBody = pBuf;
        pVabBody += *(ULONG*)pFooter;
        Memcpy(BGM_SUB_VH_BUF, pBuf, *(ULONG*)pFooter);
        spuAddr = ((VabHdr*)pVh_tbl[VAB_BGM_SUB])->fsize;
        spuAddr -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[VAB_BGM_SUB])->ps << 9);
        spuAddr += MainVbSize;
        if (spuAddr > 0x38800)
        {
            // unlike loadMainBgm's wait, this countdown does not sleep
            spuAddr = 0x96;
            do
            {
                spuAddr--;
            } while (spuAddr != 0);
            return -1;
        }
        spuAddr = 0x42FC0;
        spuAddr = MainVbSize + spuAddr;
        do
        {
            Task_sleep(1);
        } while (SsVabTransCompleted(SS_IMEDIATE) == 0);
        Vab_id[VAB_BGM_SUB] = (CHAR)SsVabOpenHeadSticky(pVabHdr, VAB_BGM_SUB, spuAddr);
        if ((SCHAR)Vab_id[VAB_BGM_SUB] == -1)
        {
            openRetries++;
            Snd_vab_close(6, 0);
            if (openRetries == 8) goto sub_bgm_giveup;
            goto sub_bgm_retry;
        }
        openRetries = 0;
        if (SsVabTransBody(pVabBody, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]) == -1)
        {
            bodyRetries++;
            Snd_vab_close((INT)(SCHAR)Vab_id[VAB_BGM_SUB], spuAddr);
            if (bodyRetries != 8) goto sub_bgm_retry;
sub_bgm_giveup:
            Task_sleep(1);
            return;    // return value undefined; callers test only for 0
        }
#ifndef LOCALE_JA_JP
        Cd_watchdog_cnt = 0;
#endif
        while (SsVabTransCompleted(SS_IMEDIATE) == 0)
        {
#ifndef LOCALE_JA_JP
            Snd_cd_watchdog();
#endif
            Task_sleep(1);
        }
        Seq_ctr[1].Seq_no = (CHAR)SsSeqOpen(pSeq0, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[1].Seq_no, SSPLAY_PAUSE, 1);
            seqVolume = (USHORT)
                    ((((INT)Seq_ctr[1].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, seqVolume, seqVolume);
        }
        Seq_ctr[2].Seq_no = (CHAR)SsSeqOpen(pSeq1, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[2].Seq_no, SSPLAY_PAUSE, 1);
            seqVolume = (USHORT)
                    ((((INT)Seq_ctr[2].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, seqVolume, seqVolume);
        }
        Seq_ctr[1].Flg = 0;
        Seq_ctr[2].Flg = 0;
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 0;
#endif
        return 0;
    }
}
