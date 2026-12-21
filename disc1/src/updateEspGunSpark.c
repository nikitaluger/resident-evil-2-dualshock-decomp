typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned int ULONG;
typedef int LONG;
#define VOID void

typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SVECTOR;
typedef struct { s32 vx; s32 vy; s32 vz; } VECTOR;

typedef struct {
    SHORT Off_x;
    SHORT Off_z;
    SHORT R_x;
    SHORT Half_R_z;
} ATTACK_WORK;

typedef struct {
    LONG X;
    LONG Y;
    LONG Z;
    USHORT W;
    USHORT D;
    SHORT Ofs_x;
    SHORT Ofs_z;
    SHORT Ofs_y;
    USHORT At_w;
    USHORT At_d;
    USHORT At_h;
    SHORT Atw_x;
    SHORT Atw_z;
} AT_DATA;

typedef struct {
    UCHAR pad[0x84];
    AT_DATA Atd[4];
} ENEMY_WORK;

typedef struct ESP_WORK {
    UCHAR Routine0;
    UCHAR Routine1;
    UCHAR Free0;
    UCHAR Free1;
    USHORT Transx;
    USHORT Transy;
    SCHAR Add_x;
    SCHAR Add_y;
    SCHAR Add_z;
    UCHAR Free2;
    SHORT Speed_x;
    SHORT Speed_y;
    SHORT Speed_z;
    USHORT Free3;
    USHORT Free4;
    USHORT Free5;
    USHORT Be_flg;
    UCHAR Wk_no;
    SCHAR Padd0;
    UCHAR Id;
    UCHAR Id2;
    UCHAR Type;
    UCHAR Mov_cnt;
    UCHAR Anm_time;
    UCHAR Anm_cnt;
    SHORT DirY;
    SHORT Mov_x;
    SHORT Mov_y;
    SHORT Mov_z;
    USHORT Tpage;
    SHORT Hot_x;
    SHORT Hot_y;
    SHORT Hot_z;
    USHORT Clut;
    SHORT Pos_x;
    SHORT Pos_y;
    SHORT Pos_z;
    USHORT Mag;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Padd1;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    SHORT Padd2;
    SHORT m[3][3];
    SHORT Padd3;
    LONG t[3];
    void *pMat;
    void *pAnmseq;
    void *pSprg;
    void *pMoveseq;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
#define pESP gEspCurrent
extern ENEMY_WORK *D_800CFDD0;
typedef struct { UCHAR Doordemo_flg; UCHAR Plight_flg; } GAME_WORK;
extern GAME_WORK gDoorDemoFlg;
#define Game gDoorDemoFlg
extern ATTACK_WORK D_800108D8;
#define Esp_aw_0e D_800108D8
extern ESP_WORK gEspSlots[];
#define Esp gEspSlots

void stageSoundEffect(ULONG, VECTOR *);
ULONG checkEnemyWeaponHit(VECTOR *, SHORT, ATTACK_WORK *, ULONG);
LONG SquareRoot0(LONG);
LONG Snd_se_dir_ck(LONG, LONG, LONG, LONG);
UCHAR spawnEspEffect(ULONG, SHORT, void *, SVECTOR *);
LONG Rnd(VOID);
VOID setFadeMode(ULONG, ULONG, ULONG, ULONG);
VOID clearFadeSlot(ULONG);
VOID setFadeEntry(ULONG, ULONG, ULONG, void *);

int abs(int);

#define ESP_FLASH_START 0
#define ESP_FLASH_STEP1 1
#define ESP_FLASH_STEP2 2
#define ESP_FLASH_OFF 3
#define ESP_FLASH_RESTART 4
#define ESP_FLASH_STEP5 5
#define ESP_FLASH_END 6
#define ESP_FLASH_DONE 7
#define ESP_RTN_NONE 0
#define ESP_BE_FREE 0
#define ANGLE_180 2048

/**
 * Updates the gun-spark ESP effect state machine. On start it plays the gun SE, checks weapon hit
 * against the current enemy hit target, spawns ESP 0x06 spark children along the shot line, and pulses
 * the player muzzle-flash light before freeing the effect.
 */
VOID updateEspGunSpark(VOID)
{
    SVECTOR spawnPos;
    VECTOR workVec;
    ATTACK_WORK attackWork;
    ENEMY_WORK* pHitEnemy;
    ESP_WORK* pSpark;
    ESP_WORK* pDone;
    LONG dist;
    ULONG heightBias;
    LONG dirToHit;
    SHORT sparkCdirZ;
    ULONG sparkCount;
    ULONG stepY;
    ULONG spawnSlot;

    attackWork = Esp_aw_0e;
    switch (pESP->Free0)
    {
    case ESP_FLASH_START:
        pESP->Be_flg = pESP->Free3;
        Game.Plight_flg = 1;
        workVec.vx = pESP->Pos_x;
        workVec.vy = pESP->Pos_y;
        workVec.vz = pESP->Pos_z;
        stageSoundEffect(0x01100001, &workVec);
        pHitEnemy = D_800CFDD0;
        checkEnemyWeaponHit((VECTOR*)&pHitEnemy->Atd[0], pESP->DirY, &attackWork, 0x3000E);
        heightBias = 0;
        if (pHitEnemy->Atd[0].Y > workVec.vy)
        {
            heightBias = (pHitEnemy->Atd[0].Y - workVec.vy) / 5;
        }
        else if (workVec.vy > pHitEnemy->Atd[0].Y)
        {
            heightBias = (workVec.vy - pHitEnemy->Atd[0].Y) / 5;
        }
        workVec.vx = __builtin_abs(pHitEnemy->Atd[0].X - pESP->Pos_x);
        workVec.vy = __builtin_abs(pHitEnemy->Atd[0].Y - pESP->Pos_y);
        workVec.vz = __builtin_abs(pHitEnemy->Atd[0].Z - pESP->Pos_z);
        dist = SquareRoot0(workVec.vy * workVec.vy + SquareRoot0(workVec.vx * workVec.vx + workVec.vz * workVec.vz) * SquareRoot0(workVec.vx * workVec.vx + workVec.vz * workVec.vz));
        dirToHit = Snd_se_dir_ck(pESP->Pos_x, pESP->Pos_z, pHitEnemy->Atd[0].X, pHitEnemy->Atd[0].Z) - pESP->DirY;
        sparkCount = (ULONG)dist / 0x1B0;
        spawnPos.vx = pESP->Hot_x;
        spawnPos.vy = pESP->Hot_y;
        spawnPos.vz = pESP->Hot_z;
        if (sparkCount == 0)
        {
            sparkCount = 1;
        }
        stepY = (ULONG)(pHitEnemy->Atd[0].Y - pESP->Pos_y) / sparkCount;
        do
        {
            sparkCount--;
            spawnSlot = spawnEspEffect(0x06012600, (SHORT)dirToHit, pESP->m, &spawnPos);
            if (spawnSlot < 0xFF)
            {
                pSpark = &Esp[spawnSlot];
                pSpark->Cdir_x = (SHORT)((Rnd() % 30) * 10 - 150);
                pSpark->Cdir_y = (SHORT)((Rnd() % 50) * 40 - 1000);
                sparkCdirZ = (Rnd() % 20) * 30 + 824;
                pSpark->Cdir_z = (Rnd() & 2) ? (SHORT)(sparkCdirZ + (heightBias + ANGLE_180)) : (SHORT)(sparkCdirZ + heightBias);
            }
            else
            {
                sparkCount = 0;
            }
            spawnPos.vy += 432;
            spawnPos.vx -= (SHORT)stepY;
        } while (sparkCount != 0);
        setFadeMode(0x100, 0, 7, 1);
        setFadeEntry(0, 0x2000, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP1:
        setFadeEntry(0, 0x1800, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP2:
        setFadeEntry(0, 0x1600, 0x00808080, 0);
        break;
    case ESP_FLASH_OFF:
        clearFadeSlot(0);
        goto next;
    case ESP_FLASH_RESTART:
        setFadeMode(0x100, 0, 7, 1);
        setFadeEntry(0, 0x1400, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP5:
        setFadeEntry(0, 0x1200, 0x00808080, 0);
        break;
    case ESP_FLASH_END:
        clearFadeSlot(0);
        pDone = pESP;
        pDone->Routine1 = 0;
        pDone->Routine0 = 0;
        pDone->Be_flg = 0;
    case ESP_FLASH_DONE:
    default:
        goto next;
    }
next:
    pESP->Free0++;
}
