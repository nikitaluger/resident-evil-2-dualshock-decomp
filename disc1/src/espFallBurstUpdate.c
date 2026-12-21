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

extern ESP_WORK *gEspCurrent;
extern u32 gIdentityMatrix[];

s32 Rnd(void);
void spawnEspEffect(u32 code, s16 dir, u32 *pMtx, void *pPos);
s32 checkEnemyAttackHit(void *pPos, s32 a, s32 h);
void padVibFadeSet(s32 a, s32 b, s32 c, s32 d);
s32 scaCheckFloor(VECTOR *v, s32 a, s32 b, s32 c);
s32 scaCheckWaterHeight(s16 x, s16 z);

/**
 * Updates a falling particle effect (ESP work entry): advances its animation frame, probes the ground
 * under it, and when it lands resets its rotation/vertical motion and spawns a pair of burst
 * particles. It also snaps the effect to the floor height when a lower floor is found.
 */
void espFallBurstUpdate(void) {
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

    if (gEspCurrent->Anm_cnt == 10) {
        gEspCurrent->Anm_cnt = 6;
        pAnm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt * 8;
        gEspCurrent->Anm_time = pAnm[2];
    }

    py = gEspCurrent->Pos_y;
    ground = checkEnemyAttackHit(&gEspCurrent->Pos_x, 0x96, 1 << (py / -0x708));
    if (ground != 0) {
        if (ground == 2) {
            padVibFadeSet(4, 0x78, 0x14, 0);
        }
        gEspCurrent->Anm_cnt = 0xB;
        pAnm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt * 8;
        gEspCurrent->Anm_time = pAnm[2];

        pEsp = gEspCurrent;
        pEsp->Rout1 = 0;
        pEsp->Rout0 = 0;
        pEsp->Transy = 0x1000;
        pEsp2 = gEspCurrent;
        pEsp2->Speed_y = 0;
        pEsp2->Add_y = 0;

        rnd_a = Rnd();
        code_a = 0x1A000000 | (u32)(gEspCurrent->Mag + (rnd_a % 8) * 0x80);
        rnd_b = Rnd();
        dir_a = (rnd_b % 10) * 12 - 624;
        spawnEspEffect(code_a, (s16)(gEspCurrent->DirY - dir_a), gIdentityMatrix, &gEspCurrent->Pos_x);

        rnd_c = Rnd();
        code_b = 0x1A000000 | (u32)(gEspCurrent->Mag + (rnd_c % 8) * 0x80);
        rnd_d = Rnd();
        dir_b = (rnd_d % 10) * 12 + 0xD90;
        spawnEspEffect(code_b, (s16)(gEspCurrent->DirY + dir_b), gIdentityMatrix, &gEspCurrent->Pos_x);
    } else {
        gEspCurrent->Transy = (u16)(gEspCurrent->Transy + 0x78);
        ground = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
        if (ground != 0 && ground < gEspCurrent->Pos_y) {
            gEspCurrent->Anm_cnt = 0xB;
            pAnm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt * 8;
            gEspCurrent->Anm_time = pAnm[2];

            pEsp = gEspCurrent;
            pEsp->Rout1 = 0;
            pEsp->Rout0 = 0;
            pEsp->Transy = 0x1000;
            pEsp2 = gEspCurrent;
            pEsp2->Speed_y = 0;
            pEsp2->Add_y = 0;
        }
        tvec.vx = gEspCurrent->Pos_x;
        tvec.vy = gEspCurrent->Pos_y;
        tvec.vz = gEspCurrent->Pos_z;
        ground = scaCheckFloor(&tvec, 2, 0x2000, 1);
        if (ground < gEspCurrent->Pos_y) {
            gEspCurrent->Anm_cnt = 8;
            pAnm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt * 8;
            gEspCurrent->Anm_time = pAnm[2];
            {
                ESP_WORK *pEsp = gEspCurrent;
                ESP_WORK *pEsp2;
                pEsp->Rout1 = 0;
                pEsp->Rout0 = 0;
                pEsp2 = gEspCurrent;
                pEsp2->Add_y = 0;
                pEsp2->Speed_y = 0;
            }
            gEspCurrent->Pos_y = (s16)ground;
        }
    }
}
