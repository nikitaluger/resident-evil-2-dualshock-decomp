/* identical to updateEspProjectileMotion in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Be_flg;
    u8 pad01;
    u8 Free0;
    u8 Free1;
    u8 pad04[4];
    s8 Add_x;
    s8 Add_y;
    s8 Add_z;
    u8 pad0B;
    s16 Speed_x;
    s16 Speed_y;
    s16 Speed_z;
    u8 pad12[2];
    s32 Free4;
    s16 Routine0;
    u8 pad1A[8];
    s16 DirY;
    s16 Mov_x;
    s16 Mov_y;
    s16 Mov_z;
    u8 pad2A[0x34 - 0x2A];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
} ESP_WORK;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u32 a;
    u32 b;
} ATTACK_WORK;

typedef void (*ESP_FN)(void);

extern ESP_WORK *gEspWork;
extern u8 gEspAttackBox[];
extern ESP_FN gEspRoutineTable[];
extern s32 gEspHitPosX;
extern s32 gEspHitPosY;
extern s32 gEspHitPosZ;
extern s32 gScaCollisionFlg;

s32 CheckEnemyWeaponHit(VECTOR *v, s16 dir, ATTACK_WORK *pAw, s32 flg);
s32 scaCheckCollision(VECTOR *v, s32 a, s32 b, s32 c);
void updateEspWorldPosition(void);

/**
 * Updates one ESP projectile: disables it when it leaves the world bounds, tests it against enemy hits
 * (running its hit routine) and floor collision, then applies drag to its speed and advances its world
 * position.
 */
void updateEspProjectileMotion(void) {
    VECTOR pos;
    u32 attackBox[2];
    ESP_WORK *pEsp;
    ESP_WORK *pEsp2;

    __builtin_memcpy(attackBox, gEspAttackBox, 8);

    pEsp = gEspWork;
    if (pEsp->Pos_x > 32000 || pEsp->Pos_z > 32000) {
        pEsp->Be_flg = 0;
        pEsp->Routine0 = 0;
    }
    pEsp2 = gEspWork;
    if (pEsp2->Pos_x < -32000 || pEsp2->Pos_z < -32000) {
        pEsp2->Be_flg = 0;
        pEsp2->Routine0 = 0;
    }

    pos.vx = gEspWork->Pos_x;
    pos.vy = gEspWork->Pos_y;
    pos.vz = gEspWork->Pos_z;

    if (CheckEnemyWeaponHit(&pos, gEspWork->DirY, (ATTACK_WORK *)attackBox, 0x30011) != 0) {
        ((VECTOR *)&gEspHitPosX)->vx = gEspWork->Pos_x;
        ((VECTOR *)&gEspHitPosX)->vy = gEspWork->Pos_y;
        ((VECTOR *)&gEspHitPosX)->vz = gEspWork->Pos_z;
        gEspRoutineTable[gEspWork->Free0]();
    } else {
        pos.vy = scaCheckCollision(&pos, 2, 0x2000, 0);
        gEspWork->Free4 = pos.vy - 10;
        if (CheckEnemyWeaponHit(&pos, gEspWork->DirY, (ATTACK_WORK *)attackBox, 0x20011) != 0) {
            gEspRoutineTable[gEspWork->Free0]();
        } else {
            if (gScaCollisionFlg == 0) {
                return;
            }
            gEspWork->Speed_x -= (s8)gEspWork->Add_x;
            gEspWork->Speed_y -= (s8)gEspWork->Add_y;
            gEspWork->Speed_z -= (s8)gEspWork->Add_z;
            gEspWork->Mov_x -= gEspWork->Speed_x;
            gEspWork->Mov_y -= gEspWork->Speed_y;
            gEspWork->Mov_z -= gEspWork->Speed_z;
            gEspWork->Speed_x -= (s8)gEspWork->Add_x;
            gEspWork->Speed_y -= (s8)gEspWork->Add_y;
            gEspWork->Speed_z -= (s8)gEspWork->Add_z;
            gEspWork->Mov_x -= gEspWork->Speed_x / 3;
            gEspWork->Mov_y -= gEspWork->Speed_y / 3;
            gEspWork->Mov_z -= gEspWork->Speed_z / 3;
            updateEspWorldPosition();
            gEspRoutineTable[gEspWork->Free1]();
        }
    }
}
