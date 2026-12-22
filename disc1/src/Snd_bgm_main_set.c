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

extern GLOBAL gGame;
#define G gGame
extern SEQCTR gBgmChannel[3];
#define Seq_ctr gBgmChannel
extern SCHAR Vab_id[7];
#define Vab_id Vab_id
extern ULONG* pVh_tbl[8];
#define pVh_tbl pVh_tbl
extern USHORT gBgmFileNo[64];
#define Main_bgm gBgmFileNo
extern BGMCTR* pBgm;
#define pBgm pBgm
extern ULONG gBgmVabSize;
#define MainVbSize gBgmVabSize
extern ULONG Snd_cd_on;
#define Snd_cd_on Snd_cd_on
extern UCHAR gVolumeBgm;
#define Volume_Bgm gVolumeBgm
extern ULONG Cd_watchdog_cnt;
#define Cd_watchdog_cnt Cd_watchdog_cnt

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

extern VOID TaskSleep(ULONG);
#define Task_sleep TaskSleep
extern VOID SpuSetTransferMode(INT);
extern SHORT SsIsEos(SHORT, SHORT);
extern VOID SsSeqStop(SHORT);
extern VOID sndSeqClose(SHORT);
extern VOID SsVabClose(SHORT);
extern ULONG CdRead(ULONG, ULONG*, ULONG, UCHAR*);
extern VOID mem_cpy(VOID*, VOID*, LONG);
#define Memcpy mem_cpy
extern SHORT vabWaitTransferComplete(SHORT);
extern SHORT SsVabOpenHeadSticky(UCHAR*, SHORT, ULONG);
extern VOID Snd_vab_close(INT, INT);
extern SHORT SsVabTransBody(UCHAR*, SHORT);
extern VOID Snd_cd_watchdog(VOID);
extern SHORT SsSeqOpen(ULONG*, SHORT);
extern VOID SsSeqPlay(SHORT, SHORT, SHORT);
extern VOID SsSeqSetVol(SHORT, SHORT, SHORT);

/**
 * Loads and starts the main BGM for the current room.
 *
 * Reads the main BGM package from CD into work memory, closes any active
 * main/sub sequences and VABs, transfers the VAB body to SPU, then opens and
 * plays sequence slot 0 at the configured BGM volume. Returns 0 on success,
 * or -1 on failure/demo mode (callers only test for 0).
 */
LONG Snd_bgm_main_set(VOID)
{
    register UCHAR* bgmData;     /* cursor into loaded BGM file, stepping back over footer */
    register UCHAR* bgmDataBase; /* 16-byte aligned start of loaded file */
    register UCHAR* vabHeader;   /* VAB header in VH buffer */
    register UCHAR* vabBody;     /* VAB body in loaded file */
    register ULONG* seqData;     /* sequence data in VH buffer */
    register ULONG readSize;     /* CdRead size (0xFFFFFFFF = failed) */
    register ULONG openRetry;    /* header open failures, gives up at 8 */
    register ULONG transRetry;   /* body transfer failures, gives up at 8 */
    USHORT bgmVol;               /* sequence volume scaled by Volume_Bgm */

    if (!SysFlag(SYS_DEMO_MODE))
    {
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 1;
#endif
        openRetry = 0;
        transRetry = 0;
main_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
        MainVbSize = 0;
        if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
        {
            if (Seq_ctr[0].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[0].Seq_no);
                }
                Seq_ctr[0].Flg = 0;
            }
            sndSeqClose((SHORT)(SCHAR)Seq_ctr[0].Seq_no);
            Seq_ctr[0].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[VAB_BGM_MAIN] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[VAB_BGM_MAIN]);
            *((SCHAR*)&Vab_id[VAB_BGM_MAIN]) = -1;
        }
        if (pBgm->Main == 0xFF) return -1;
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
            sndSeqClose((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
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
            sndSeqClose((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
            Seq_ctr[2].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[VAB_BGM_SUB] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
            *((SCHAR*)&Vab_id[VAB_BGM_SUB]) = -1;
        }
        bgmData = G.pFree_work;
        bgmData += 0x10;
        bgmDataBase = (UCHAR*)((UINT)bgmData & 0xFFFFFFF0);
        readSize = CdRead((UINT)((USHORT*)Main_bgm)[pBgm->Main & 0x3F], (ULONG*)bgmDataBase, CD_READ_TASK, (UCHAR*)"              MAIN BGM");
        if (readSize == 0xFFFFFFFF) return -1;
        bgmData = bgmDataBase + readSize;
        bgmData -= 4;
        seqData = (ULONG*)BGM_MAIN_VH_BUF;
        seqData = (ULONG*)(*(ULONG*)bgmData + (ULONG)seqData);
        bgmData -= 4;
        vabHeader = BGM_MAIN_VH_BUF;
        vabHeader = (UCHAR*)(*(ULONG*)bgmData + (ULONG)vabHeader);
        pVh_tbl[VAB_BGM_MAIN] = (ULONG*)vabHeader;
        bgmData -= 4;
        vabBody = bgmDataBase;
        vabBody += *(ULONG*)bgmData;
        Memcpy(BGM_MAIN_VH_BUF, bgmDataBase, *(ULONG*)bgmData);
        MainVbSize = ((VabHdr*)pVh_tbl[VAB_BGM_MAIN])->fsize;
        MainVbSize -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[VAB_BGM_MAIN])->ps << 9);
        if (MainVbSize > 0x38800)
        {
            MainVbSize = 0x96;
            do
            {
                Task_sleep(1);
                MainVbSize--;
            } while (MainVbSize != 0);
            return -1;
        }
        do
        {
            Task_sleep(1);
        } while (vabWaitTransferComplete(SS_IMEDIATE) == 0);
        Vab_id[VAB_BGM_MAIN] = (CHAR)SsVabOpenHeadSticky(vabHeader, VAB_BGM_MAIN, 0x42FC0);
        if ((SCHAR)Vab_id[VAB_BGM_MAIN] == -1)
        {
            openRetry++;
            Snd_vab_close(5, 0);
            if (openRetry == 8) goto main_bgm_giveup;
            goto main_bgm_retry;
        }
        openRetry = 0;
        if (SsVabTransBody(vabBody, (SHORT)(SCHAR)Vab_id[VAB_BGM_MAIN]) == -1)
        {
            transRetry++;
            Snd_vab_close((INT)(SCHAR)Vab_id[VAB_BGM_MAIN], 0x42FC0);
            if (transRetry != 8) goto main_bgm_retry;
main_bgm_giveup:
            Task_sleep(1);
            return;    /* return value undefined; callers test only for 0 */
        }
#ifndef LOCALE_JA_JP
        Cd_watchdog_cnt = 0;
#endif
        while (vabWaitTransferComplete(SS_IMEDIATE) == 0)
        {
#ifndef LOCALE_JA_JP
            Snd_cd_watchdog();
#endif
            Task_sleep(1);
        }
        Seq_ctr[0].Seq_no = (CHAR)SsSeqOpen(seqData, (SHORT)(SCHAR)Vab_id[VAB_BGM_MAIN]);
        if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[0].Seq_no, SSPLAY_PAUSE, 1);
            bgmVol = (USHORT)
                    ((((INT)Seq_ctr[0].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, bgmVol, bgmVol);
        }
        Seq_ctr[0].Flg = 0;
        Task_sleep(1);
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 0;
#endif
        return 0;
    }
}
