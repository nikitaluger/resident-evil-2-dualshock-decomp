/* identical to func_80059A00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
#define VOID void

typedef struct EDT_TABLE_WORK
{
    UCHAR id_check;
    UCHAR pan_prog;
    UCHAR tone_pri;
    UCHAR monopoly;
} EDT_TABLE_WORK;

extern EDT_TABLE_WORK* gEdtTable[6];
extern SCHAR gVabId[16];
extern ULONG* gVabHeadTable[8];
extern USHORT gCoreEdtTable[24];
extern USHORT gCoreVbdTable[24];
extern INT gCdWatchdogCount;
extern ULONG gSndCdOn;

#define pEdt_adr gEdtTable
#define Vab_id gVabId
#define pVh_tbl gVabHeadTable
#define Core_edh gCoreEdtTable
#define Core_vbd gCoreVbdTable
#define Cd_watchdog_cnt gCdWatchdogCount
#define Snd_cd_on gSndCdOn

#define SE_BANK_CORE 4
#define CORE_VB_READ 4
#define CD_READ_TASK 1
#define CD_READ_VSYNC 0
#define CD_STREAM_FILE 0
#define SPU_TRANSFER_BY_DMA 0
#define SS_IMEDIATE 0
#define CORE_EDT_BUF ((UCHAR*)0x801F9D10)
#define CORE_VB_BUF ((UCHAR*)0x80198000)
#define VB_STREAM_BUF ((ULONG*)0x801BFA14)
extern UCHAR D_80011548[];
extern UCHAR D_80011560[];
#define CORE_EDH_STR D_80011548
#define CORE_VBD_STR D_80011560

VOID taskSleep(ULONG);
VOID spuSetTransferMode(INT);
VOID releaseVabSlot(SHORT);
ULONG cdReadSectors(UINT, ULONG*, INT, UCHAR*);
INT cdReadSectorsToVab(UINT, INT, ULONG*, INT, UCHAR*);
SHORT ssVabTransCompleted(SHORT);
SHORT ssVabOpenHeadSticky(UCHAR*, SHORT, INT);
SHORT ssVabTransBody(UCHAR*, SHORT);
VOID closeVabSlot(INT, INT);
VOID cdWatchdog(VOID);
VOID buildPlayerModelPackets(VOID);

#define Task_sleep taskSleep
#define SpuSetTransferMode spuSetTransferMode
#define SsVabClose releaseVabSlot
#define Cd_read cdReadSectors
#define Cd_read_s cdReadSectorsToVab
#define SsVabTransCompleted ssVabTransCompleted
#define SsVabOpenHeadSticky ssVabOpenHeadSticky
#define SsVabTransBody ssVabTransBody
#define Snd_vab_close closeVabSlot
#define Snd_cd_watchdog cdWatchdog
#define Pl_set_packet buildPlayerModelPackets

/**
 * Loads the sound-effect core VAB bank for a core type from CD: reads the EDT header, opens the VAB
 * head, then transfers the VBD body either into memory (mode 4) or as a CD stream, retrying up to
 * eight times on failure and closing the SE core slot first.
 */
VOID loadSeCoreVab(UCHAR coreType, UCHAR mode)
{
    register ULONG edtSize;
    register UCHAR* pData;
    register ULONG Retry;
    register ULONG Retry2;

    Snd_cd_on = 1;
    Retry = 0;
    Retry2 = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    if (((SCHAR*)Vab_id)[SE_BANK_CORE] != -1)
    {
        SsVabClose(((SCHAR*)Vab_id)[SE_BANK_CORE]);
        ((SCHAR*)Vab_id)[SE_BANK_CORE] = -1;
    }
    pData = CORE_EDT_BUF;
    pEdt_adr[SE_BANK_CORE] = (EDT_TABLE_WORK*)pData;
    edtSize = Cd_read(Core_edh[coreType], (ULONG*)pData, CD_READ_TASK, CORE_EDH_STR);
    pVh_tbl[SE_BANK_CORE] = (ULONG*)(pData + *(ULONG*)(pData + edtSize - 8));
    do
    {
        Task_sleep(1);
    } while (SsVabTransCompleted(SS_IMEDIATE) == 0);
    ((SCHAR*)Vab_id)[SE_BANK_CORE] = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_CORE], SE_BANK_CORE, 0x1020);
    if (((SCHAR*)Vab_id)[SE_BANK_CORE] == -1)
    {
        Retry++;
        Snd_vab_close(4, 0);
        if (Retry == 8) goto give_up;
        goto retry;
    }
    Retry = 0;
    if (mode == 4)
    {
        Cd_read(Core_vbd[coreType], (ULONG*)CORE_VB_BUF, CD_READ_VSYNC, CORE_VBD_STR);
        if (SsVabTransBody(CORE_VB_BUF, ((SCHAR*)Vab_id)[SE_BANK_CORE]) == -1)
        {
            Retry2++;
            Snd_vab_close(((SCHAR*)Vab_id)[SE_BANK_CORE], 0x1020);
            if (Retry2 != 8) goto retry;
give_up:
            Task_sleep(1);
            return;
        }
        Cd_watchdog_cnt = 0;
        while (SsVabTransCompleted(SS_IMEDIATE) == 0)
        {
            Snd_cd_watchdog();
            Task_sleep(1);
        }
    }
    else
    {
        if (Cd_read_s(Core_vbd[coreType], CD_STREAM_FILE, VB_STREAM_BUF, ((SCHAR*)Vab_id)[SE_BANK_CORE], CORE_VBD_STR) == -1) goto retry;
        Pl_set_packet();
    }
    Task_sleep(1);
    Snd_cd_on = 0;
}
