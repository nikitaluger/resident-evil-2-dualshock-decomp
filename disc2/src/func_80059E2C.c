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

extern EDT_TABLE_WORK* D_800DBB30[6];
extern SCHAR D_800D4C00[16];
extern ULONG* D_800D7558[8];
extern INT D_800A7F68;
extern ULONG D_800E2A3C;
extern ROOM_WORK* D_800CE2DC;
extern UCHAR D_800C43C8;
extern ULONG D_800EADF8;

#define pEdt_adr D_800DBB30
#define Vab_id D_800D4C00
#define pVh_tbl D_800D7558
#define Cd_watchdog_cnt D_800A7F68
#define Snd_cd_on D_800E2A3C
#define G_pRoom D_800CE2DC
#define Reverb_flg D_800C43C8
#define RoomVbSize D_800EADF8

#define SE_BANK_ROOM 2
#define SE_BANK_ENEMY 3
#define SE_BANK_ROOM_COPY 5
#define SPU_TRANSFER_BY_DMA 0
#define SS_IMEDIATE 0

VOID func_80031FB0(ULONG);
VOID func_800796E0(INT);
VOID func_80084E78(SHORT);
VOID func_8005977C(VOID);
SHORT func_80085D88(SHORT);
SHORT func_80085320(UCHAR*, SHORT, INT);
SHORT func_80085A24(UCHAR*, SHORT);
VOID func_800594A0(INT, INT);
VOID func_8005CF48(VOID);

#define Task_sleep func_80031FB0
#define SpuSetTransferMode func_800796E0
#define SsVabClose func_80084E78
#define Snd_key_off_all func_8005977C
#define SsVabTransCompleted func_80085D88
#define SsVabOpenHeadSticky func_80085320
#define SsVabTransBody func_80085A24
#define Snd_vab_close func_800594A0
#define Snd_cd_watchdog func_8005CF48

VOID func_80059E2C(VOID)
{
    SHORT sts;
    INT retry_cnt;
    INT trans_cnt;

    Snd_cd_on = 1;
    retry_cnt = 0;
    trans_cnt = 0;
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
        sts = SsVabTransCompleted(SS_IMEDIATE);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_ROOM], SE_BANK_ROOM, 0x14440);
    Vab_id[SE_BANK_ROOM] = (CHAR)sts;
    if ((SCHAR)Vab_id[SE_BANK_ROOM] == -1)
    {
        retry_cnt++;
        Snd_vab_close(2, 0);
        if (retry_cnt == 8) goto room_load_done;
        goto retry;
    }
    retry_cnt = 0;
    sts = SsVabTransBody((UCHAR*)(G_pRoom)->pVb0, (SHORT)(SCHAR)Vab_id[SE_BANK_ROOM]);
    if (sts == -1)
    {
        trans_cnt++;
        Snd_vab_close((INT)(SCHAR)Vab_id[SE_BANK_ROOM], 0x14440);
        if (trans_cnt != 8) goto retry;
room_load_done:
        Task_sleep(1);
        return;
    }
    Cd_watchdog_cnt = 0;
    while (sts = SsVabTransCompleted(SS_IMEDIATE), sts == 0)
    {
        Snd_cd_watchdog();
        Task_sleep(1);
    }
    Task_sleep(1);
    Snd_cd_on = 0;
    return;
}
