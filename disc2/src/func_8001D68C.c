/* identical to func_8001D68C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pGp;
    u8 pad1;
    u8 Time;
    u8 pad3;
    s32 unk4;
} SSEQUENCE;

typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 pad2[6];
    s8 Add_x;
    s8 Add_y;
    s8 Add_z;
    u8 padB;
    s16 Speed_x;
    s16 Speed_y;
    s16 Speed_z;
    u8 pad12[6];
    u16 Be_flg;
    u8 pad1A[6];
    u8 Anm_time;
    u8 Anm_cnt;
    u8 pad22[2];
    s16 Mov_x;
    s16 Mov_y;
    s16 Mov_z;
    u8 pad2A[0x46];
    SSEQUENCE *pAnmseq;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern void (*D_8009D824[])();
void func_8001D894(void);

void func_8001D68C(s32 arg0) {
    SSEQUENCE *pAnm;

    if (arg0 != 0) {
        D_8009D824[D_800DCB88->Routine0]();
    }
    func_8001D894();
    D_8009D824[D_800DCB88->Routine1]();
    if ((D_800DCB88->Be_flg & 2) != 0) {
        D_800DCB88->Mov_x = (s16) (D_800DCB88->Mov_x + D_800DCB88->Speed_x);
        D_800DCB88->Mov_y = (s16) (D_800DCB88->Mov_y + D_800DCB88->Speed_y);
        D_800DCB88->Mov_z = (s16) (D_800DCB88->Mov_z + D_800DCB88->Speed_z);
        D_800DCB88->Speed_x = (s16) (D_800DCB88->Speed_x + (s8) D_800DCB88->Add_x);
        D_800DCB88->Speed_y = (s16) (D_800DCB88->Speed_y + (s8) D_800DCB88->Add_y);
        D_800DCB88->Speed_z = (s16) (D_800DCB88->Speed_z + (s8) D_800DCB88->Add_z);
    }
    if ((D_800DCB88->Be_flg & 1) != 0) {
        if (D_800DCB88->Anm_time == 0) {
            D_800DCB88->Anm_cnt = (u8) (D_800DCB88->Anm_cnt + (D_800DCB88->Be_flg & 1));
            pAnm = &D_800DCB88->pAnmseq[D_800DCB88->Anm_cnt];
            if (pAnm->Time == 0) {
                if (pAnm->pGp == 0) {
                    D_800DCB88->Be_flg = D_800DCB88->Routine0 = D_800DCB88->Routine1 = 0;
                }
            } else if (pAnm->Time == 0xFF) {
                D_800DCB88->Anm_cnt = pAnm->pGp;
                pAnm = D_800DCB88->pAnmseq;
                pAnm += D_800DCB88->Anm_cnt;
            }
            D_800DCB88->Anm_time = pAnm->Time;
        }
        D_800DCB88->Anm_time = (u8) (D_800DCB88->Anm_time - 1);
    }
}
