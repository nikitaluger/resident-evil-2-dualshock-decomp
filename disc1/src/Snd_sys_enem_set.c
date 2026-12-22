void Snd_vab_close();
s16 SsVabOpenHeadSticky();
s16 vabWaitTransferComplete();
s32 CdRead();
s32 Cd_read_s();
s32 Pl_set_packet();
s32 TaskSleep();
s32 SpuSetTransferMode();
s32 SsVabClose();
extern char Snd_enemy_edt_name[];
extern char Snd_enemy_vbd_name[];
extern u16 gEnemySoundSectorLo;
extern u8 gEnemySoundSectorHi;
extern char gEnemyVabInfo[];
extern char D_800A7B20[];
extern char D_800A7B22[];
extern char D_800A7B23[];
extern u8 Enemy_vab_id;
extern s8 gEnemyVabId[];
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern s16 Cd_file_no;
extern u8 Cd_Fsum;
extern s32 pVh_tbl_enemy;
extern s32 pEdt_adr_enemy;
extern s32 Snd_cd_on;
extern s32 RoomVbSize;
extern u8 D_801F8E08[];

/**
 * Loads the current enemy's sound VAB (voice/SE bank) from CD into SPU, retrying on failure. Sets the
 * sound-CD-busy flag while loading and clears it on success.
 */
void Snd_sys_enem_set(void) {
    s32 vab_body_addr;
    s32 entry_offset;
    s32 retry_count;
    s32 entry_offset2;
    s8 vab_id;
    s32 enemy_vab_kind;

    Snd_cd_on = 1;
    retry_count = 0;
loop_1:
    TaskSleep(1);
    SpuSetTransferMode(0);
    enemy_vab_kind = Enemy_vab_id;
    vab_body_addr = 0x14440;
    vab_body_addr = RoomVbSize + vab_body_addr;
    if (gEnemyVabId[0] != -1) {
        SsVabClose(gEnemyVabId[0]);
        gEnemyVabId[0] = -1;
    }
    if (enemy_vab_kind != 0xFF) {
        entry_offset = enemy_vab_kind * 0x10;
        pEdt_adr_enemy = 0x801F8E10;
        Cd_Fsize = *(s32 *)(gEnemyVabInfo + entry_offset);
        Cd_file_no = 0x161;
        Cd_Fsector = gEnemySoundSectorLo + (gEnemySoundSectorHi << 0x10) + (*(u16 *)(D_800A7B20 + entry_offset) + (*(D_800A7B22 + entry_offset) << 0x10));
        Cd_Fsum = *(D_800A7B23 + entry_offset);
        pVh_tbl_enemy = *(s32 *)(CdRead(0x161, 0x801F8E10, 3, Snd_enemy_edt_name) + 0x801F8E08) + 0x801F8E10;
        do {
            TaskSleep(1);
        } while ((vabWaitTransferComplete(0) << 0x10) == 0);
        vab_id = SsVabOpenHeadSticky(pVh_tbl_enemy, 3, vab_body_addr);
        gEnemyVabId[0] = vab_id;
        if (vab_id == -1) {
            retry_count += 1;
            Snd_vab_close(3, 0);
            if (retry_count == 8) {
                TaskSleep(1);
                return;
            }
            goto loop_1;
        }
        retry_count = 0;
        entry_offset2 = (enemy_vab_kind * 0x10) | 8;
        Cd_Fsize = *(s32 *)(gEnemyVabInfo + entry_offset2);
        Cd_file_no = 0x161;
        Cd_Fsector = gEnemySoundSectorLo + (gEnemySoundSectorHi << 0x10) + (*(u16 *)(D_800A7B20 + entry_offset2) + (*(D_800A7B22 + entry_offset2) << 0x10));
        Cd_Fsum = *(D_800A7B23 + entry_offset2);
        if (Cd_read_s(0x161, 1, 0x801BFA14, vab_id, Snd_enemy_vbd_name) != -1) {
            Pl_set_packet();
            TaskSleep(1);
            Snd_cd_on = 0;
        } else {
            goto loop_1;
        }
    }
}
