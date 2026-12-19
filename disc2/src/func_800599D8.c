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

extern EDT_TABLE_WORK* D_800DBB30[6];
extern SCHAR D_800D4C00[16];
extern ULONG* D_800D7558[8];
extern USHORT D_800A8074[24];
extern USHORT D_800A80A4[24];
extern INT D_800A7F68;
extern ULONG D_800E2A3C;

#define pEdt_adr D_800DBB30
#define Vab_id D_800D4C00
#define pVh_tbl D_800D7558
#define Core_edh D_800A8074
#define Core_vbd D_800A80A4
#define Cd_watchdog_cnt D_800A7F68
#define Snd_cd_on D_800E2A3C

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

VOID func_80031FB0(ULONG);
VOID func_800796E0(INT);
VOID func_80084E78(SHORT);
ULONG func_80012FB8(UINT, ULONG*, INT, UCHAR*);
INT func_800132B0(UINT, INT, ULONG*, INT, UCHAR*);
SHORT func_80085D88(SHORT);
SHORT func_80085320(UCHAR*, SHORT, INT);
SHORT func_80085A24(UCHAR*, SHORT);
VOID func_800594A0(INT, INT);
VOID func_8005CF48(VOID);
VOID func_80029C94(VOID);

#define Task_sleep func_80031FB0
#define SpuSetTransferMode func_800796E0
#define SsVabClose func_80084E78
#define Cd_read func_80012FB8
#define Cd_read_s func_800132B0
#define SsVabTransCompleted func_80085D88
#define SsVabOpenHeadSticky func_80085320
#define SsVabTransBody func_80085A24
#define Snd_vab_close func_800594A0
#define Snd_cd_watchdog func_8005CF48
#define Pl_set_packet func_80029C94

VOID func_800599D8(UCHAR core_type_no, UCHAR sw)
{
    register ULONG Size;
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
    Size = Cd_read(Core_edh[core_type_no], (ULONG*)pData, CD_READ_TASK, CORE_EDH_STR);
    pVh_tbl[SE_BANK_CORE] = (ULONG*)(pData + *(ULONG*)(pData + Size - 8));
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
    if (sw == 4)
    {
        Cd_read(Core_vbd[core_type_no], (ULONG*)CORE_VB_BUF, CD_READ_VSYNC, CORE_VBD_STR);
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
        if (Cd_read_s(Core_vbd[core_type_no], CD_STREAM_FILE, VB_STREAM_BUF, ((SCHAR*)Vab_id)[SE_BANK_CORE], CORE_VBD_STR) == -1) goto retry;
        Pl_set_packet();
    }
    Task_sleep(1);
    Snd_cd_on = 0;
}
