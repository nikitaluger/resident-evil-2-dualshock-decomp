/* identical to updateEspImpactEffect in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern ESP_WORK *gEspWork;

s32 spawnEsp(u32 arg0, s16 arg1, void *arg2, void *arg3);
s32 CheckEnemyWeaponHit(VECTOR *arg0, s16 arg1, void *arg2, s32 arg3);
void soundEffect(u32 arg0, void *arg1);

/**
 * Per-frame ESP impact effect for a weapon hit: a small state machine that plays the impact sound,
 * checks the hit point (and a point 1800 units higher) against enemy weapon colliders, adjusts the
 * effect's motion and spawns the spark/particle effects for each stage. Ends by clearing the effect's
 * active flags and routines.
 */
void updateEspImpactEffect(void) {
    VECTOR hitPos;
    ATTACK_WORK_PAIR attackWork;

    attackWork = *(ATTACK_WORK_PAIR *)D_8001093C;
    hitPos.vx = gEspWork->Pos_x;
    hitPos.vy = gEspWork->Pos_y;
    hitPos.vz = gEspWork->Pos_z;
    switch (gEspWork->Free3) {
    case 0:
        gEspWork->Free3 = 1;
        gEspWork->Be_flg = 0x8403;
        gEspWork->Routine0 = 0;
        gEspWork->Routine1 = 0x31;
        soundEffect(0x01130001, &hitPos);
        if (!(gEspWork->Be_flg & 0x80)) {
            CheckEnemyWeaponHit(&hitPos, gEspWork->DirY, &attackWork.Tbl[0], 0x1002000B);
            hitPos.vy += 1800;
            CheckEnemyWeaponHit(&hitPos, gEspWork->DirY, &attackWork.Tbl[0], 0x1002000B);
        } else {
            CheckEnemyWeaponHit(&hitPos, gEspWork->DirY, &attackWork.Tbl[1], 0x1002000B);
            hitPos.vy += 1800;
            CheckEnemyWeaponHit(&hitPos, gEspWork->DirY, &attackWork.Tbl[1], 0x1002000B);
        }
        if (gEspWork->Free2 == 0xFF) {
            gEspWork->Pos_y -= 470;
            gEspWork->Speed_x = 0;
            gEspWork->Speed_y = 240;
            gEspWork->Add_x = 0;
            gEspWork->Add_y = 0;
        } else {
            gEspWork->Speed_x = 0;
            gEspWork->Speed_y = 240;
            gEspWork->Add_x = -23;
            gEspWork->Add_y = 0;
        }
        spawnEsp(0x030F2000, gEspWork->DirY, &gIdentityMatrix, &gEspWork->Pos_x);
        spawnEsp(0x040C2000, gEspWork->DirY, &gIdentityMatrix, &gEspWork->Pos_x);
        spawnEsp(0x041D1800, gEspWork->DirY, &gIdentityMatrix, &gEspWork->Pos_x);
        break;
    case 1:
        gEspWork->Free3 = 2;
        if (gEspWork->Free2 == 0xFF) {
            gEspWork->Pos_y -= 600;
        }
        spawnEsp(0x031F2000, gEspWork->DirY, &gIdentityMatrix, &gEspWork->Pos_x);
        if (gEspWork->Free2 == 0xFF) {
            gEspWork->Pos_y -= 470;
        }
        break;
    case 2:
        gEspWork->Free3 = 3;
        if (gEspWork->Free2 == 0xFF) {
            gEspWork->Pos_y -= 600;
        }
        spawnEsp(0x03142000, gEspWork->DirY, &gIdentityMatrix, &gEspWork->Pos_x);
        break;
    case 3:
        gEspWork->Free3 = 4;
        if (gEspWork->Free2 == 0xFF) {
            gEspWork->Pos_y -= 600;
        }
        spawnEsp(0x040D2800, gEspWork->DirY, &gIdentityMatrix, &gEspWork->Pos_x);
        break;
    case 4:
        if (gEspWork->Free2 == 0xFF) {
            gEspWork->Pos_y -= 600;
        }
        spawnEsp(0x030F2000, gEspWork->DirY, &gIdentityMatrix, &gEspWork->Pos_x);
        gEspWork->Be_flg = (gEspWork->Routine0 = (gEspWork->Routine1 = 0));
        break;
    }
}
