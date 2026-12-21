/* identical to updateEspGunFlash in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;
#define pESP gEspWork
extern ENEMY_WORK *D_800CFD88;
typedef struct { UCHAR Doordemo_flg; UCHAR Plight_flg; } GAME_WORK;
extern GAME_WORK gDoorDemoFlag;
#define Game gDoorDemoFlag
extern ATTACK_WORK D_800108D8;
#define Esp_aw_0e D_800108D8
extern ESP_WORK gEspWorkArray[];
#define Esp gEspWorkArray

void soundEffect(ULONG, VECTOR *);
ULONG CheckEnemyWeaponHit(VECTOR *, SHORT, ATTACK_WORK *, ULONG);
LONG isqrt(LONG);
LONG calcDirectionAngle(LONG, LONG, LONG, LONG);
UCHAR spawnEsp(ULONG, SHORT, void *, SVECTOR *);
LONG randByte(VOID);
VOID fadeSet(ULONG, ULONG, ULONG, ULONG);
VOID stopFade(ULONG);
VOID fadeAdjust(ULONG, ULONG, ULONG, void *);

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
 * Updates the gun-flash ESP effect: performs weapon-hit check, spawns spark particles along the shot
 * line, and steps screen-flash fade states.
 */
VOID updateEspGunFlash(VOID)
{
    SVECTOR svec;
    VECTOR tvec;
    ATTACK_WORK Aw;
    ENEMY_WORK* pHit;
    ESP_WORK* pEsp;
    ESP_WORK* pDone;
    LONG dist;
    ULONG extra_z;
    LONG dir;
    SHORT cdir_z;
    ULONG count;
    ULONG step_x;
    ULONG bRet;

    Aw = Esp_aw_0e;
    switch (pESP->Free0)
    {
    case ESP_FLASH_START:
        pESP->Be_flg = pESP->Free3;
        Game.Plight_flg = 1;
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        soundEffect(0x01100001, &tvec);
        pHit = D_800CFD88;
        CheckEnemyWeaponHit((VECTOR*)&pHit->Atd[0], pESP->DirY, &Aw, 0x3000E);
        extra_z = 0;
        if (pHit->Atd[0].Y > tvec.vy)
        {
            extra_z = (pHit->Atd[0].Y - tvec.vy) / 5;
        }
        else if (tvec.vy > pHit->Atd[0].Y)
        {
            extra_z = (tvec.vy - pHit->Atd[0].Y) / 5;
        }
        tvec.vx = __builtin_abs(pHit->Atd[0].X - pESP->Pos_x);
        tvec.vy = __builtin_abs(pHit->Atd[0].Y - pESP->Pos_y);
        tvec.vz = __builtin_abs(pHit->Atd[0].Z - pESP->Pos_z);
        dist = isqrt(tvec.vy * tvec.vy + isqrt(tvec.vx * tvec.vx + tvec.vz * tvec.vz) * isqrt(tvec.vx * tvec.vx + tvec.vz * tvec.vz));
        dir = calcDirectionAngle(pESP->Pos_x, pESP->Pos_z, pHit->Atd[0].X, pHit->Atd[0].Z) - pESP->DirY;
        count = (ULONG)dist / 0x1B0;
        svec.vx = pESP->Hot_x;
        svec.vy = pESP->Hot_y;
        svec.vz = pESP->Hot_z;
        if (count == 0)
        {
            count = 1;
        }
        step_x = (ULONG)(pHit->Atd[0].Y - pESP->Pos_y) / count;
        do
        {
            count--;
            bRet = spawnEsp(0x06012600, (SHORT)dir, pESP->m, &svec);
            if (bRet < 0xFF)
            {
                pEsp = &Esp[bRet];
                pEsp->Cdir_x = (SHORT)((randByte() % 30) * 10 - 150);
                pEsp->Cdir_y = (SHORT)((randByte() % 50) * 40 - 1000);
                cdir_z = (randByte() % 20) * 30 + 824;
                pEsp->Cdir_z = (randByte() & 2) ? (SHORT)(cdir_z + (extra_z + ANGLE_180)) : (SHORT)(cdir_z + extra_z);
            }
            else
            {
                count = 0;
            }
            svec.vy += 432;
            svec.vx -= (SHORT)step_x;
        } while (count != 0);
        fadeSet(0x100, 0, 7, 1);
        fadeAdjust(0, 0x2000, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP1:
        fadeAdjust(0, 0x1800, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP2:
        fadeAdjust(0, 0x1600, 0x00808080, 0);
        break;
    case ESP_FLASH_OFF:
        stopFade(0);
        goto next;
    case ESP_FLASH_RESTART:
        fadeSet(0x100, 0, 7, 1);
        fadeAdjust(0, 0x1400, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP5:
        fadeAdjust(0, 0x1200, 0x00808080, 0);
        break;
    case ESP_FLASH_END:
        stopFade(0);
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
