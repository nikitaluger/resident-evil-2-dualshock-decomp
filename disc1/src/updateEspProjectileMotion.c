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

extern ESP_WORK *gEspCurrent;
extern u8 D_80010908[];
extern ESP_FN gEspRoutines[];
extern s32 gEspImpactPosX;
extern s32 gEspImpactPosY;
extern s32 gEspImpactPosZ;
extern s32 gScaCollisionFlags;

s32 checkEnemyWeaponHit(VECTOR *v, s16 dir, ATTACK_WORK *pAw, s32 flg);
s32 scaCheckFloor(VECTOR *v, s32 a, s32 b, s32 c);
void espUpdatePosition(void);

/**
 * Advances an active ESP projectile each frame. Kills it when out of world bounds, checks enemy and
 * floor collision to trigger impact callbacks, otherwise applies drag to velocity/movement, updates
 * position, and invokes the follow-up ESP callback.
 */
void updateEspProjectileMotion(void) {
    VECTOR pos;
    u32 attackSize[2];
    ESP_WORK *esp;
    ESP_WORK *espBounds;

    __builtin_memcpy(attackSize, D_80010908, 8);

    esp = gEspCurrent;
    if (esp->Pos_x > 32000 || esp->Pos_z > 32000) {
        esp->Be_flg = 0;
        esp->Routine0 = 0;
    }
    espBounds = gEspCurrent;
    if (espBounds->Pos_x < -32000 || espBounds->Pos_z < -32000) {
        espBounds->Be_flg = 0;
        espBounds->Routine0 = 0;
    }

    pos.vx = gEspCurrent->Pos_x;
    pos.vy = gEspCurrent->Pos_y;
    pos.vz = gEspCurrent->Pos_z;

    if (checkEnemyWeaponHit(&pos, gEspCurrent->DirY, (ATTACK_WORK *)attackSize, 0x30011) != 0) {
        ((VECTOR *)&gEspImpactPosX)->vx = gEspCurrent->Pos_x;
        ((VECTOR *)&gEspImpactPosX)->vy = gEspCurrent->Pos_y;
        ((VECTOR *)&gEspImpactPosX)->vz = gEspCurrent->Pos_z;
        gEspRoutines[gEspCurrent->Free0]();
    } else {
        pos.vy = scaCheckFloor(&pos, 2, 0x2000, 0);
        gEspCurrent->Free4 = pos.vy - 10;
        if (checkEnemyWeaponHit(&pos, gEspCurrent->DirY, (ATTACK_WORK *)attackSize, 0x20011) != 0) {
            gEspRoutines[gEspCurrent->Free0]();
        } else {
            if (gScaCollisionFlags == 0) {
                return;
            }
            gEspCurrent->Speed_x -= (s8)gEspCurrent->Add_x;
            gEspCurrent->Speed_y -= (s8)gEspCurrent->Add_y;
            gEspCurrent->Speed_z -= (s8)gEspCurrent->Add_z;
            gEspCurrent->Mov_x -= gEspCurrent->Speed_x;
            gEspCurrent->Mov_y -= gEspCurrent->Speed_y;
            gEspCurrent->Mov_z -= gEspCurrent->Speed_z;
            gEspCurrent->Speed_x -= (s8)gEspCurrent->Add_x;
            gEspCurrent->Speed_y -= (s8)gEspCurrent->Add_y;
            gEspCurrent->Speed_z -= (s8)gEspCurrent->Add_z;
            gEspCurrent->Mov_x -= gEspCurrent->Speed_x / 3;
            gEspCurrent->Mov_y -= gEspCurrent->Speed_y / 3;
            gEspCurrent->Mov_z -= gEspCurrent->Speed_z / 3;
            espUpdatePosition();
            gEspRoutines[gEspCurrent->Free1]();
        }
    }
}
