/* identical to func_8002453C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;
extern u8 D_8009DB00[];
s32 func_8001CBE8(s32, s16, u8 *, void *);
void func_8005BA00(s32, s32 *);

void func_8002453C(void) {
    s32 sp10[3];
    s32 sp20[3];
    SSEQUENCE *pAnm;

    D_800DCB88->Transx = 0x1000;
    D_800DCB88->Transy = 0x1000;
    D_800DCB88->Anm_cnt = 10;
    pAnm = D_800DCB88->pAnmseq + D_800DCB88->Anm_cnt;
    D_800DCB88->Anm_time = pAnm->Time;
    D_800DCB88->Speed_x = 0;
    D_800DCB88->Add_x = 0;
    D_800DCB88->Speed_y = 0;
    D_800DCB88->Add_y = 0;
    D_800DCB88->Routine1 = 0;
    switch (D_800DCB88->Padd0 & 0x7F) {
    case 0:
        D_800DCB88->Padd0 = 3;
        D_800DCB88->Cdir_z = 0;
        if ((s8) D_800DCB88->Padd0 & 0x80) {
            return;
        }
        sp10[0] = D_800DCB88->Pos_x;
        sp10[1] = D_800DCB88->Pos_y;
        sp10[2] = D_800DCB88->Pos_z;
        sp20[0] = D_800DCB88->Mov_x;
        sp20[1] = D_800DCB88->Mov_y;
        sp20[2] = D_800DCB88->Mov_z;
        func_8005BA00(0x031D0001, sp10);
        func_8001CBE8(0x04091800, D_800DCB88->DirY, D_8009DB00, &D_800DCB88->Pos_x);
        return;
    case 1:
        D_800DCB88->Padd0 = 3;
        D_800DCB88->Cdir_x = 0x400;
        D_800DCB88->Cdir_y = 0x800;
        D_800DCB88->Cdir_z = 0;
        break;
    case 2:
        D_800DCB88->Padd0 = 3;
        D_800DCB88->Cdir_x = 0xC00;
        D_800DCB88->Cdir_y = 0x800;
        D_800DCB88->Cdir_z = 0;
        break;
    default:
        return;
    }
}
