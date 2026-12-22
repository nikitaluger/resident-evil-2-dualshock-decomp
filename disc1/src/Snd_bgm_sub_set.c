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
extern USHORT gSubBgmFileNo[64];
#define Sub_bgm gSubBgmFileNo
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

extern VOID TaskSleep(ULONG);
#define Task_sleep TaskSleep
extern VOID SpuSetTransferMode(INT);
#define SpuSetTransferMode SpuSetTransferMode
extern SHORT SsIsEos(SHORT, SHORT);
#define SsIsEos SsIsEos
extern VOID SsSeqStop(SHORT);
#define SsSeqStop SsSeqStop
extern VOID sndSeqClose(SHORT);
#define sndSeqClose sndSeqClose
extern VOID SsVabClose(SHORT);
#define SsVabClose SsVabClose
extern ULONG CdRead(ULONG, ULONG*, ULONG, UCHAR*);
#define CdRead CdRead
extern VOID mem_cpy(VOID*, VOID*, LONG);
#define Memcpy mem_cpy
extern SHORT vabWaitTransferComplete(SHORT);
#define vabWaitTransferComplete vabWaitTransferComplete
extern SHORT SsVabOpenHeadSticky(UCHAR*, SHORT, ULONG);
#define SsVabOpenHeadSticky SsVabOpenHeadSticky
extern VOID Snd_vab_close(INT, INT);
#define Snd_vab_close Snd_vab_close
extern SHORT SsVabTransBody(UCHAR*, SHORT);
#define SsVabTransBody SsVabTransBody
extern VOID Snd_cd_watchdog(VOID);
#define Snd_cd_watchdog Snd_cd_watchdog
extern SHORT SsSeqOpen(ULONG*, SHORT);
#define SsSeqOpen SsSeqOpen
extern VOID SsSeqPlay(SHORT, SHORT, SHORT);
#define SsSeqPlay SsSeqPlay
extern VOID SsSeqSetVol(SHORT, SHORT, SHORT);
#define SsSeqSetVol SsSeqSetVol

/**
 * Loads and starts the sub BGM for the current room.
 *
 * Reads the sub BGM package from CD into work memory, closes any active
 * sub sequences (slots 1 and 2) and the sub VAB, transfers the VAB body to
 * SPU after the main VAB, then opens and plays both sub sequences at the
 * configured BGM volume. Returns 0 on success, or -1 on failure/demo mode
 * (callers only test for 0).
 */
LONG Snd_bgm_sub_set(VOID)
{
    register UCHAR* bgmData;     /* cursor into loaded BGM file, stepping back over footer */
    register UCHAR* bgmDataBase; /* 16-byte aligned start of loaded file */
    register UCHAR* vabHeader;   /* VAB header in VH buffer */
    register UCHAR* vabBody;     /* VAB body in loaded file */
    register ULONG* subSeqData0; /* first sub sequence (Seq_ctr[1]) in VH buffer */
    register ULONG* subSeqData1; /* second sub sequence (Seq_ctr[2]) in VH buffer */
    register ULONG readSize;     /* CdRead size (0xFFFFFFFF = failed) */
    register ULONG openRetry;    /* header open failures, gives up at 8 */
    register ULONG transRetry;   /* body transfer failures, gives up at 8 */
    register ULONG vabWork;      /* sub VAB body size for overflow check, then SPU transfer address */
    USHORT bgmVol;               /* sequence volume scaled by Volume_Bgm */

    if (!SysFlag(SYS_DEMO_MODE))
    {
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 1;
#endif
        openRetry = 0;
        transRetry = 0;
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
        if (pBgm->Sub == 0xFF) return -1;
        bgmData = G.pFree_work;
        bgmData += 0x10;
        bgmDataBase = (UCHAR*)((UINT)bgmData & 0xFFFFFFF0);
        readSize = CdRead((UINT)((USHORT*)Sub_bgm)[pBgm->Sub & 0x3F], (ULONG*)bgmDataBase, CD_READ_TASK, (UCHAR*)"              SUB BGM");
        if (readSize == 0xFFFFFFFF) return -1;
        bgmData = bgmDataBase + readSize;
        subSeqData0 = (ULONG*)BGM_SUB_VH_BUF;
        bgmData -= 8;
        subSeqData1 = (ULONG*)BGM_SUB_VH_BUF;
        subSeqData1 = (ULONG*)(*(ULONG*)bgmData + (ULONG)subSeqData1);
        bgmData -= 4;
        vabHeader = (UCHAR*)(*(ULONG*)bgmData + (ULONG)subSeqData0);
        pVh_tbl[VAB_BGM_SUB] = (ULONG*)vabHeader;
        bgmData -= 4;
        vabBody = bgmDataBase;
        vabBody += *(ULONG*)bgmData;
        Memcpy(BGM_SUB_VH_BUF, bgmDataBase, *(ULONG*)bgmData);
        vabWork = ((VabHdr*)pVh_tbl[VAB_BGM_SUB])->fsize;
        vabWork -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[VAB_BGM_SUB])->ps << 9);
        vabWork += MainVbSize;
        if (vabWork > 0x38800)
        {
            /* unlike the main BGM wait, this countdown does not sleep */
            vabWork = 0x96;
            do
            {
                vabWork--;
            } while (vabWork != 0);
            return -1;
        }
        vabWork = 0x42FC0;
        vabWork = MainVbSize + vabWork;
        do
        {
            Task_sleep(1);
        } while (vabWaitTransferComplete(SS_IMEDIATE) == 0);
        Vab_id[VAB_BGM_SUB] = (CHAR)SsVabOpenHeadSticky(vabHeader, VAB_BGM_SUB, vabWork);
        if ((SCHAR)Vab_id[VAB_BGM_SUB] == -1)
        {
            openRetry++;
            Snd_vab_close(6, 0);
            if (openRetry == 8) goto sub_bgm_giveup;
            goto sub_bgm_retry;
        }
        openRetry = 0;
        if (SsVabTransBody(vabBody, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]) == -1)
        {
            transRetry++;
            Snd_vab_close((INT)(SCHAR)Vab_id[VAB_BGM_SUB], vabWork);
            if (transRetry != 8) goto sub_bgm_retry;
sub_bgm_giveup:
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
        Seq_ctr[1].Seq_no = (CHAR)SsSeqOpen(subSeqData0, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[1].Seq_no, SSPLAY_PAUSE, 1);
            bgmVol = (USHORT)
                    ((((INT)Seq_ctr[1].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, bgmVol, bgmVol);
        }
        Seq_ctr[2].Seq_no = (CHAR)SsSeqOpen(subSeqData1, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[2].Seq_no, SSPLAY_PAUSE, 1);
            bgmVol = (USHORT)
                    ((((INT)Seq_ctr[2].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, bgmVol, bgmVol);
        }
        Seq_ctr[1].Flg = 0;
        Seq_ctr[2].Flg = 0;
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 0;
#endif
        return 0;
    }
}
