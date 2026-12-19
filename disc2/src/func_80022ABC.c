/* identical to func_80022ABC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u8 Rout0;
    u8 Rout1;
    u8 pad02[4];
    u16 Transy;
    u8 pad08;
    s8 Add_y;
    u8 pad0A[4];
    s16 Speed_y;
    u8 pad10[0x10];
    u8 Anm_time;
    u8 Anm_cnt;
    s16 DirY;
    u8 pad24[0x10];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u16 Mag;
    u8 pad3C[0x34];
    u8 *pAnmseq;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern u32 D_8009DB00[];

s32 func_80015FE8(void);
void func_8001CBE8(u32 code, s16 dir, u32 *pMtx, void *pPos);
s32 func_80035158(void *pPos, s32 a, s32 h);
void func_800395D4(s32 a, s32 b, s32 c, s32 d);
s32 func_8004FB78(VECTOR *v, s32 a, s32 b, s32 c);
s32 func_8005278C(s16 x, s16 z);

void func_80022ABC(void) {
    VECTOR tvec;
    s32 ground;
    u8 *pAnm;
    s32 py;
    s32 rnd_a;
    s32 rnd_b;
    s32 rnd_c;
    s32 rnd_d;
    s32 dir_a;
    s32 dir_b;
    u32 code_a;
    u32 code_b;
    ESP_WORK *pEsp;
    ESP_WORK *pEsp2;

    if (D_800DCB88->Anm_cnt == 10) {
        D_800DCB88->Anm_cnt = 6;
        pAnm = D_800DCB88->pAnmseq + D_800DCB88->Anm_cnt * 8;
        D_800DCB88->Anm_time = pAnm[2];
    }

    py = D_800DCB88->Pos_y;
    ground = func_80035158(&D_800DCB88->Pos_x, 0x96, 1 << (py / -0x708));
    if (ground != 0) {
        if (ground == 2) {
            func_800395D4(4, 0x78, 0x14, 0);
        }
        D_800DCB88->Anm_cnt = 0xB;
        pAnm = D_800DCB88->pAnmseq + D_800DCB88->Anm_cnt * 8;
        D_800DCB88->Anm_time = pAnm[2];

        pEsp = D_800DCB88;
        pEsp->Rout1 = 0;
        pEsp->Rout0 = 0;
        pEsp->Transy = 0x1000;
        pEsp2 = D_800DCB88;
        pEsp2->Speed_y = 0;
        pEsp2->Add_y = 0;

        rnd_a = func_80015FE8();
        code_a = 0x1A000000 | (u32)(D_800DCB88->Mag + (rnd_a % 8) * 0x80);
        rnd_b = func_80015FE8();
        dir_a = (rnd_b % 10) * 12 - 624;
        func_8001CBE8(code_a, (s16)(D_800DCB88->DirY - dir_a), D_8009DB00, &D_800DCB88->Pos_x);

        rnd_c = func_80015FE8();
        code_b = 0x1A000000 | (u32)(D_800DCB88->Mag + (rnd_c % 8) * 0x80);
        rnd_d = func_80015FE8();
        dir_b = (rnd_d % 10) * 12 + 0xD90;
        func_8001CBE8(code_b, (s16)(D_800DCB88->DirY + dir_b), D_8009DB00, &D_800DCB88->Pos_x);
    } else {
        D_800DCB88->Transy = (u16)(D_800DCB88->Transy + 0x78);
        ground = func_8005278C(D_800DCB88->Pos_x, D_800DCB88->Pos_z);
        if (ground != 0 && ground < D_800DCB88->Pos_y) {
            D_800DCB88->Anm_cnt = 0xB;
            pAnm = D_800DCB88->pAnmseq + D_800DCB88->Anm_cnt * 8;
            D_800DCB88->Anm_time = pAnm[2];

            pEsp = D_800DCB88;
            pEsp->Rout1 = 0;
            pEsp->Rout0 = 0;
            pEsp->Transy = 0x1000;
            pEsp2 = D_800DCB88;
            pEsp2->Speed_y = 0;
            pEsp2->Add_y = 0;
        }
        tvec.vx = D_800DCB88->Pos_x;
        tvec.vy = D_800DCB88->Pos_y;
        tvec.vz = D_800DCB88->Pos_z;
        ground = func_8004FB78(&tvec, 2, 0x2000, 1);
        if (ground < D_800DCB88->Pos_y) {
            D_800DCB88->Anm_cnt = 8;
            pAnm = D_800DCB88->pAnmseq + D_800DCB88->Anm_cnt * 8;
            D_800DCB88->Anm_time = pAnm[2];
            {
                ESP_WORK *pEsp = D_800DCB88;
                ESP_WORK *pEsp2;
                pEsp->Rout1 = 0;
                pEsp->Rout0 = 0;
                pEsp2 = D_800DCB88;
                pEsp2->Add_y = 0;
                pEsp2->Speed_y = 0;
            }
            D_800DCB88->Pos_y = (s16)ground;
        }
    }
}
