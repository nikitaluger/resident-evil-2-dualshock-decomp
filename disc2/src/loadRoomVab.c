/* identical to func_80059E54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct EDT_TABLE_WORK
{
    UCHAR id_check;
    UCHAR pan_prog;
    UCHAR tone_pri;
    UCHAR monopoly;
} EDT_TABLE_WORK;

typedef struct VabHdr
{
    LONG form;
    LONG ver;
    LONG id;
    ULONG fsize;
    USHORT reserved0;
    USHORT ps;
} VabHdr;

typedef struct ROOM_WORK
{
    UCHAR pad0[6];
    UCHAR Reverb_lv;
    UCHAR pad7;
    ULONG* pEdt0;
    VabHdr* pVh0;
    ULONG* pVb0;
} ROOM_WORK;

extern EDT_TABLE_WORK* gEdtTable[6];
extern SCHAR gVabId[16];
extern ULONG* gVabHeadTable[8];
extern INT gCdWatchdogCount;
extern ULONG gSndCdOn;
extern ROOM_WORK* gRoomWork;
extern UCHAR gReverbFlag;
extern ULONG gRoomVabSize;

#define pEdt_adr gEdtTable
#define Vab_id gVabId
#define pVh_tbl gVabHeadTable
#define Cd_watchdog_cnt gCdWatchdogCount
#define Snd_cd_on gSndCdOn
#define G_pRoom gRoomWork
#define Reverb_flg gReverbFlag
#define RoomVbSize gRoomVabSize

#define SE_BANK_ROOM 2
#define SE_BANK_ENEMY 3
#define SE_BANK_ROOM_COPY 5
#define SPU_TRANSFER_BY_DMA 0
#define SS_IMEDIATE 0

VOID taskSleep(ULONG);
VOID spuSetTransferMode(INT);
VOID releaseVabSlot(SHORT);
VOID sndKeyOffAll(VOID);
SHORT ssVabTransCompleted(SHORT);
SHORT ssVabOpenHeadSticky(UCHAR*, SHORT, INT);
SHORT ssVabTransBody(UCHAR*, SHORT);
VOID closeVabSlot(INT, INT);
VOID cdWatchdog(VOID);

#define Task_sleep taskSleep
#define SpuSetTransferMode spuSetTransferMode
#define SsVabClose releaseVabSlot
#define Snd_key_off_all sndKeyOffAll
#define SsVabTransCompleted ssVabTransCompleted
#define SsVabOpenHeadSticky ssVabOpenHeadSticky
#define SsVabTransBody ssVabTransBody
#define Snd_vab_close closeVabSlot
#define Snd_cd_watchdog cdWatchdog

/**
 * Loads the current room's sound bank (VAB) into SPU memory: closes the open room and enemy banks,
 * sizes the room bank from its header, then opens the head and DMA-transfers the body, retrying on
 * failure. Called by setupRoom when a room is entered.
 */
VOID loadRoomVab(VOID)
{
    SHORT vabStatus;
    INT retryCount;
    INT transferRetryCount;

    Snd_cd_on = 1;
    retryCount = 0;
    transferRetryCount = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    Snd_key_off_all();
    if ((SCHAR)Vab_id[SE_BANK_ROOM] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[SE_BANK_ROOM]);
        *((SCHAR*)&Vab_id[SE_BANK_ROOM]) = -1;
    }
    if ((SCHAR)Vab_id[SE_BANK_ENEMY] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[SE_BANK_ENEMY]);
        *((SCHAR*)&Vab_id[SE_BANK_ENEMY]) = -1;
    }
    if ((G_pRoom)->pVh0 == NULL)
    {
        RoomVbSize = 0;
        return;
    }
    Reverb_flg = (G_pRoom)->Reverb_lv << 2;
    RoomVbSize = ((VabHdr*)(G_pRoom)->pVh0)->fsize;
    RoomVbSize -= 0xA20 + (((VabHdr*)(G_pRoom)->pVh0)->ps << 9);
    RoomVbSize &= ~0xF;
    pEdt_adr[SE_BANK_ROOM] = pEdt_adr[SE_BANK_ROOM_COPY] = (EDT_TABLE_WORK*)(G_pRoom)->pEdt0;
    pVh_tbl[SE_BANK_ROOM] = (G_pRoom)->pVh0;
    do
    {
        Task_sleep(1);
        vabStatus = SsVabTransCompleted(SS_IMEDIATE);
    } while (vabStatus == 0);
    vabStatus = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_ROOM], SE_BANK_ROOM, 0x14440);
    Vab_id[SE_BANK_ROOM] = (CHAR)vabStatus;
    if ((SCHAR)Vab_id[SE_BANK_ROOM] == -1)
    {
        retryCount++;
        Snd_vab_close(2, 0);
        if (retryCount == 8) goto room_load_done;
        goto retry;
    }
    retryCount = 0;
    vabStatus = SsVabTransBody((UCHAR*)(G_pRoom)->pVb0, (SHORT)(SCHAR)Vab_id[SE_BANK_ROOM]);
    if (vabStatus == -1)
    {
        transferRetryCount++;
        Snd_vab_close((INT)(SCHAR)Vab_id[SE_BANK_ROOM], 0x14440);
        if (transferRetryCount != 8) goto retry;
room_load_done:
        Task_sleep(1);
        return;
    }
    Cd_watchdog_cnt = 0;
    while (vabStatus = SsVabTransCompleted(SS_IMEDIATE), vabStatus == 0)
    {
        Snd_cd_watchdog();
        Task_sleep(1);
    }
    Task_sleep(1);
    Snd_cd_on = 0;
    return;
}
