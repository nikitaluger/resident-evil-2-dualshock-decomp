typedef struct {
    u8 id_check;
    u8 pan_prog;
    u8 tone_pri;
    u8 monopoly;
} EDT_TABLE_WORK;

extern EDT_TABLE_WORK *pEdt_adr[6];
extern s8 Vab_id[16];
extern u32 *pVh_tbl[8];
extern u16 Core_edh[24];
extern u16 Core_vbd[24];
extern s32 Cd_watchdog_cnt;
extern u32 Snd_cd_on;

extern u8 CORE_EDH_STR[];
extern u8 CORE_VBD_STR[];

void TaskSleep(u32);
void SpuSetTransferMode(s32);
void SsVabClose(s16);
u32 CdRead(u32, u32 *, s32, u8 *);
s32 Cd_read_s(u32, s32, u32 *, s32, u8 *);
s16 vabWaitTransferComplete(s16);
s16 SsVabOpenHeadSticky(u8 *, s16, s32);
s16 SsVabTransBody(u8 *, s16);
void Snd_vab_close(s32, s32);
void Snd_cd_watchdog(void);
void Pl_set_packet(void);

/**
 * Loads a core sound VAB bank (EDH/VBD) for the given core type.
 * Retries on open/transfer failure, using streaming read when sw != 4.
 */
void loadCoreSoundVab(u8 core_type_no, u8 sw)
{
    register u32 Size;
    register u8 *pData;
    register u32 Retry;
    register u32 Retry2;

    Snd_cd_on = 1;
    Retry = 0;
    Retry2 = 0;
retry:
    TaskSleep(1);
    SpuSetTransferMode(0);
    if (Vab_id[4] != -1)
    {
        SsVabClose(Vab_id[4]);
        Vab_id[4] = -1;
    }
    pData = (u8 *)0x801F9D10;
    pEdt_adr[4] = (EDT_TABLE_WORK *)pData;
    Size = CdRead(Core_edh[core_type_no], (u32 *)pData, 1, CORE_EDH_STR);
    pVh_tbl[4] = (u32 *)(pData + *(u32 *)(pData + Size - 8));
    do
    {
        TaskSleep(1);
    } while (vabWaitTransferComplete(0) == 0);
    Vab_id[4] = SsVabOpenHeadSticky((u8 *)pVh_tbl[4], 4, 0x1020);
    if (Vab_id[4] == -1)
    {
        Retry++;
        Snd_vab_close(4, 0);
        if (Retry == 8) goto give_up;
        goto retry;
    }
    Retry = 0;
    if (sw == 4)
    {
        CdRead(Core_vbd[core_type_no], (u32 *)0x80198000, 0, CORE_VBD_STR);
        if (SsVabTransBody((u8 *)0x80198000, Vab_id[4]) == -1)
        {
            Retry2++;
            Snd_vab_close(Vab_id[4], 0x1020);
            if (Retry2 != 8) goto retry;
give_up:
            TaskSleep(1);
            return;
        }
        Cd_watchdog_cnt = 0;
        while (vabWaitTransferComplete(0) == 0)
        {
            Snd_cd_watchdog();
            TaskSleep(1);
        }
    }
    else
    {
        if (Cd_read_s(Core_vbd[core_type_no], 0, (u32 *)0x801BFA14, Vab_id[4], CORE_VBD_STR) == -1) goto retry;
        Pl_set_packet();
    }
    TaskSleep(1);
    Snd_cd_on = 0;
}
