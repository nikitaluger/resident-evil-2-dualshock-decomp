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

extern EDT_TABLE_WORK* pEdt_adr[6];
extern SCHAR Vab_id[16];
extern ULONG* pVh_tbl[8];
extern INT Cd_watchdog_cnt;
extern ULONG Snd_cd_on;
extern ROOM_WORK* gCurrentRoom;
extern UCHAR Reverb_flg;
extern ULONG RoomVbSize;

#define pEdt_adr pEdt_adr
#define Vab_id Vab_id
#define pVh_tbl pVh_tbl
#define Cd_watchdog_cnt Cd_watchdog_cnt
#define Snd_cd_on Snd_cd_on
#define G_pRoom gCurrentRoom
#define Reverb_flg Reverb_flg
#define RoomVbSize RoomVbSize

#define SE_BANK_ROOM 2
#define SE_BANK_ENEMY 3
#define SE_BANK_ROOM_COPY 5
#define SPU_TRANSFER_BY_DMA 0
#define SS_IMEDIATE 0

VOID TaskSleep(ULONG);
VOID SpuSetTransferMode(INT);
VOID SsVabClose(SHORT);
VOID sndResetVoices(VOID);
SHORT vabWaitTransferComplete(SHORT);
SHORT SsVabOpenHeadSticky(UCHAR*, SHORT, INT);
SHORT SsVabTransBody(UCHAR*, SHORT);
VOID Snd_vab_close(INT, INT);
VOID Snd_cd_watchdog(VOID);

#define Task_sleep TaskSleep
#define SpuSetTransferMode SpuSetTransferMode
#define SsVabClose SsVabClose
#define Snd_key_off_all sndResetVoices
#define vabWaitTransferComplete vabWaitTransferComplete
#define SsVabOpenHeadSticky SsVabOpenHeadSticky
#define SsVabTransBody SsVabTransBody
#define Snd_vab_close Snd_vab_close
#define Snd_cd_watchdog Snd_cd_watchdog

/**
 * Loads the room's sound bank: closes the previous room and enemy VABs, derives the room VAB body size
 * from its header, opens the room VAB head (retrying up to 8 times) and DMA-transfers the body while
 * petting the CD watchdog. Snd_cd_on stays set only while a transfer is in progress.
 */
VOID Snd_sys_room_set(VOID)
{
    SHORT status;
    INT retryCount;
    INT transferCount;

    Snd_cd_on = 1;
    retryCount = 0;
    transferCount = 0;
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
        status = vabWaitTransferComplete(SS_IMEDIATE);
    } while (status == 0);
    status = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_ROOM], SE_BANK_ROOM, 0x14440);
    Vab_id[SE_BANK_ROOM] = (CHAR)status;
    if ((SCHAR)Vab_id[SE_BANK_ROOM] == -1)
    {
        retryCount++;
        Snd_vab_close(2, 0);
        if (retryCount == 8) goto room_load_done;
        goto retry;
    }
    retryCount = 0;
    status = SsVabTransBody((UCHAR*)(G_pRoom)->pVb0, (SHORT)(SCHAR)Vab_id[SE_BANK_ROOM]);
    if (status == -1)
    {
        transferCount++;
        Snd_vab_close((INT)(SCHAR)Vab_id[SE_BANK_ROOM], 0x14440);
        if (transferCount != 8) goto retry;
room_load_done:
        Task_sleep(1);
        return;
    }
    Cd_watchdog_cnt = 0;
    while (status = vabWaitTransferComplete(SS_IMEDIATE), status == 0)
    {
        Snd_cd_watchdog();
        Task_sleep(1);
    }
    Task_sleep(1);
    Snd_cd_on = 0;
    return;
}
