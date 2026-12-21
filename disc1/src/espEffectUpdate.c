typedef struct { s32 vx, vy, vz; } VECTOR;
typedef struct { u8 b[8]; } ATTACK_WORK;
typedef struct { ATTACK_WORK Tbl[2]; } ATTACK_WORK_PAIR;

typedef struct {
    u8 Routine0;    /* 0x00 */
    u8 Routine1;    /* 0x01 */
    u8 Free0;       /* 0x02 */
    u8 Free1;       /* 0x03 */
    u16 Transx;     /* 0x04 */
    u16 Transy;     /* 0x06 */
    s8 Add_x;       /* 0x08 */
    s8 Add_y;       /* 0x09 */
    s8 Add_z;       /* 0x0A */
    u8 Free2;       /* 0x0B */
    s16 Speed_x;    /* 0x0C */
    s16 Speed_y;    /* 0x0E */
    s16 Speed_z;    /* 0x10 */
    u16 Free3;      /* 0x12 */
    u16 Free4;      /* 0x14 */
    u16 Free5;      /* 0x16 */
    u16 Be_flg;     /* 0x18 */
    u8 Wk_no;       /* 0x1A */
    s8 Padd0;       /* 0x1B */
    u8 Id;          /* 0x1C */
    u8 Id2;         /* 0x1D */
    u8 Type;        /* 0x1E */
    u8 Mov_cnt;     /* 0x1F */
    u8 Anm_time;    /* 0x20 */
    u8 Anm_cnt;     /* 0x21 */
    s16 DirY;       /* 0x22 */
    s16 Mov_x;      /* 0x24 */
    s16 Mov_y;      /* 0x26 */
    u8 pad28[0x34 - 0x28];
    s16 Pos_x;      /* 0x34 */
    s16 Pos_y;      /* 0x36 */
    s16 Pos_z;      /* 0x38 */
} ESP_WORK;

extern u8 D_8001093C[];
extern u8 gIdentityMatrix[];
extern ESP_WORK *gEspCurrent;

s32 spawnEspEffect(u32 arg0, s16 arg1, void *arg2, void *arg3);
s32 checkEnemyWeaponHit(VECTOR *arg0, s16 arg1, void *arg2, s32 arg3);
void stageSoundEffect(u32 arg0, void *arg1);

/**
 * Per-frame step of one ESP effect slot. Free3 walks a five-stage sequence: state 0 sets the slot's
 * motion and flags, plays the effect sound and does two enemy-weapon hit checks at two heights
 * (selecting the second attack entry when Be_flg has bit 7), then spawns the effect's visual parts at
 * the slot position; states 1-4 spawn further parts and state 4 retires the slot.
 */
void espEffectUpdate(void) {
    VECTOR hitPos;
    ATTACK_WORK_PAIR attackWork;

    attackWork = *(ATTACK_WORK_PAIR *)D_8001093C;
    hitPos.vx = gEspCurrent->Pos_x;
    hitPos.vy = gEspCurrent->Pos_y;
    hitPos.vz = gEspCurrent->Pos_z;
    switch (gEspCurrent->Free3) {
    case 0:
        gEspCurrent->Free3 = 1;
        gEspCurrent->Be_flg = 0x8403;
        gEspCurrent->Routine0 = 0;
        gEspCurrent->Routine1 = 0x31;
        stageSoundEffect(0x01130001, &hitPos);
        if (!(gEspCurrent->Be_flg & 0x80)) {
            checkEnemyWeaponHit(&hitPos, gEspCurrent->DirY, &attackWork.Tbl[0], 0x1002000B);
            hitPos.vy += 1800;
            checkEnemyWeaponHit(&hitPos, gEspCurrent->DirY, &attackWork.Tbl[0], 0x1002000B);
        } else {
            checkEnemyWeaponHit(&hitPos, gEspCurrent->DirY, &attackWork.Tbl[1], 0x1002000B);
            hitPos.vy += 1800;
            checkEnemyWeaponHit(&hitPos, gEspCurrent->DirY, &attackWork.Tbl[1], 0x1002000B);
        }
        if (gEspCurrent->Free2 == 0xFF) {
            gEspCurrent->Pos_y -= 470;
            gEspCurrent->Speed_x = 0;
            gEspCurrent->Speed_y = 240;
            gEspCurrent->Add_x = 0;
            gEspCurrent->Add_y = 0;
        } else {
            gEspCurrent->Speed_x = 0;
            gEspCurrent->Speed_y = 240;
            gEspCurrent->Add_x = -23;
            gEspCurrent->Add_y = 0;
        }
        spawnEspEffect(0x030F2000, gEspCurrent->DirY, &gIdentityMatrix, &gEspCurrent->Pos_x);
        spawnEspEffect(0x040C2000, gEspCurrent->DirY, &gIdentityMatrix, &gEspCurrent->Pos_x);
        spawnEspEffect(0x041D1800, gEspCurrent->DirY, &gIdentityMatrix, &gEspCurrent->Pos_x);
        break;
    case 1:
        gEspCurrent->Free3 = 2;
        if (gEspCurrent->Free2 == 0xFF) {
            gEspCurrent->Pos_y -= 600;
        }
        spawnEspEffect(0x031F2000, gEspCurrent->DirY, &gIdentityMatrix, &gEspCurrent->Pos_x);
        if (gEspCurrent->Free2 == 0xFF) {
            gEspCurrent->Pos_y -= 470;
        }
        break;
    case 2:
        gEspCurrent->Free3 = 3;
        if (gEspCurrent->Free2 == 0xFF) {
            gEspCurrent->Pos_y -= 600;
        }
        spawnEspEffect(0x03142000, gEspCurrent->DirY, &gIdentityMatrix, &gEspCurrent->Pos_x);
        break;
    case 3:
        gEspCurrent->Free3 = 4;
        if (gEspCurrent->Free2 == 0xFF) {
            gEspCurrent->Pos_y -= 600;
        }
        spawnEspEffect(0x040D2800, gEspCurrent->DirY, &gIdentityMatrix, &gEspCurrent->Pos_x);
        break;
    case 4:
        if (gEspCurrent->Free2 == 0xFF) {
            gEspCurrent->Pos_y -= 600;
        }
        spawnEspEffect(0x030F2000, gEspCurrent->DirY, &gIdentityMatrix, &gEspCurrent->Pos_x);
        gEspCurrent->Be_flg = (gEspCurrent->Routine0 = (gEspCurrent->Routine1 = 0));
        break;
    }
}
