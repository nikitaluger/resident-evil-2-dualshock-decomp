/* identical to updateEspFallingEffect in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;
extern u32 gIdentityMatrix[];

s32 randByte(void);
void spawnEsp(u32 code, s16 dir, u32 *pMtx, void *pPos);
s32 checkEnemyAttackHit(void *pPos, s32 a, s32 h);
void padVibFadeSet(s32 a, s32 b, s32 c, s32 d);
s32 scaCheckCollision(VECTOR *v, s32 a, s32 b, s32 c);
s32 getGroundHeight(s16 x, s16 z);

/**
 * Updates a falling ESP effect: advances it until it hits ground or collision, then plays the
 * splash/impact animation and spawns splash particles.
 */
void updateEspFallingEffect(void) {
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

    if (gEspWork->Anm_cnt == 10) {
        gEspWork->Anm_cnt = 6;
        pAnm = gEspWork->pAnmseq + gEspWork->Anm_cnt * 8;
        gEspWork->Anm_time = pAnm[2];
    }

    py = gEspWork->Pos_y;
    ground = checkEnemyAttackHit(&gEspWork->Pos_x, 0x96, 1 << (py / -0x708));
    if (ground != 0) {
        if (ground == 2) {
            padVibFadeSet(4, 0x78, 0x14, 0);
        }
        gEspWork->Anm_cnt = 0xB;
        pAnm = gEspWork->pAnmseq + gEspWork->Anm_cnt * 8;
        gEspWork->Anm_time = pAnm[2];

        pEsp = gEspWork;
        pEsp->Rout1 = 0;
        pEsp->Rout0 = 0;
        pEsp->Transy = 0x1000;
        pEsp2 = gEspWork;
        pEsp2->Speed_y = 0;
        pEsp2->Add_y = 0;

        rnd_a = randByte();
        code_a = 0x1A000000 | (u32)(gEspWork->Mag + (rnd_a % 8) * 0x80);
        rnd_b = randByte();
        dir_a = (rnd_b % 10) * 12 - 624;
        spawnEsp(code_a, (s16)(gEspWork->DirY - dir_a), gIdentityMatrix, &gEspWork->Pos_x);

        rnd_c = randByte();
        code_b = 0x1A000000 | (u32)(gEspWork->Mag + (rnd_c % 8) * 0x80);
        rnd_d = randByte();
        dir_b = (rnd_d % 10) * 12 + 0xD90;
        spawnEsp(code_b, (s16)(gEspWork->DirY + dir_b), gIdentityMatrix, &gEspWork->Pos_x);
    } else {
        gEspWork->Transy = (u16)(gEspWork->Transy + 0x78);
        ground = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
        if (ground != 0 && ground < gEspWork->Pos_y) {
            gEspWork->Anm_cnt = 0xB;
            pAnm = gEspWork->pAnmseq + gEspWork->Anm_cnt * 8;
            gEspWork->Anm_time = pAnm[2];

            pEsp = gEspWork;
            pEsp->Rout1 = 0;
            pEsp->Rout0 = 0;
            pEsp->Transy = 0x1000;
            pEsp2 = gEspWork;
            pEsp2->Speed_y = 0;
            pEsp2->Add_y = 0;
        }
        tvec.vx = gEspWork->Pos_x;
        tvec.vy = gEspWork->Pos_y;
        tvec.vz = gEspWork->Pos_z;
        ground = scaCheckCollision(&tvec, 2, 0x2000, 1);
        if (ground < gEspWork->Pos_y) {
            gEspWork->Anm_cnt = 8;
            pAnm = gEspWork->pAnmseq + gEspWork->Anm_cnt * 8;
            gEspWork->Anm_time = pAnm[2];
            {
                ESP_WORK *pEsp = gEspWork;
                ESP_WORK *pEsp2;
                pEsp->Rout1 = 0;
                pEsp->Rout0 = 0;
                pEsp2 = gEspWork;
                pEsp2->Add_y = 0;
                pEsp2->Speed_y = 0;
            }
            gEspWork->Pos_y = (s16)ground;
        }
    }
}
