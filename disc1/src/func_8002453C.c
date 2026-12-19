typedef struct {
    u16 unk0;
    u8 Time;
    u8 pad;
    s32 unk4;
} SSEQUENCE;

typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 unk02;
    u8 unk03;
    s16 Transx;
    s16 Transy;
    u8 Add_x;
    u8 Add_y;
    u8 pad0A[2];
    s16 Speed_x;
    s16 Speed_y;
    u8 pad10[8];
    s16 Be_flg;
    u8 pad1A;
    u8 Padd0;
    u8 unk1C;
    u8 pad1D[3];
    u8 Anm_time;
    u8 Anm_cnt;
    s16 DirY;
    s16 Mov_x;
    s16 Mov_y;
    s16 Mov_z;
    u8 pad2A[0xA];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 pad3A[0xA];
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u8 pad4A[0x26];
    SSEQUENCE *pAnmseq;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern u8 GsIDMATRIX[];
s32 espSpawn(s32, s16, u8 *, void *);
void stageSoundEffect(s32, s32 *);

void func_8002453C(void) {
    s32 sp10[3];
    s32 sp20[3];
    SSEQUENCE *pAnm;

    gEspCurrent->Transx = 0x1000;
    gEspCurrent->Transy = 0x1000;
    gEspCurrent->Anm_cnt = 10;
    pAnm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt;
    gEspCurrent->Anm_time = pAnm->Time;
    gEspCurrent->Speed_x = 0;
    gEspCurrent->Add_x = 0;
    gEspCurrent->Speed_y = 0;
    gEspCurrent->Add_y = 0;
    gEspCurrent->Routine1 = 0;
    switch (gEspCurrent->Padd0 & 0x7F) {
    case 0:
        gEspCurrent->Padd0 = 3;
        gEspCurrent->Cdir_z = 0;
        if ((s8) gEspCurrent->Padd0 & 0x80) {
            return;
        }
        sp10[0] = gEspCurrent->Pos_x;
        sp10[1] = gEspCurrent->Pos_y;
        sp10[2] = gEspCurrent->Pos_z;
        sp20[0] = gEspCurrent->Mov_x;
        sp20[1] = gEspCurrent->Mov_y;
        sp20[2] = gEspCurrent->Mov_z;
        stageSoundEffect(0x031D0001, sp10);
        espSpawn(0x04091800, gEspCurrent->DirY, GsIDMATRIX, &gEspCurrent->Pos_x);
        return;
    case 1:
        gEspCurrent->Padd0 = 3;
        gEspCurrent->Cdir_x = 0x400;
        gEspCurrent->Cdir_y = 0x800;
        gEspCurrent->Cdir_z = 0;
        break;
    case 2:
        gEspCurrent->Padd0 = 3;
        gEspCurrent->Cdir_x = 0xC00;
        gEspCurrent->Cdir_y = 0x800;
        gEspCurrent->Cdir_z = 0;
        break;
    default:
        return;
    }
}
