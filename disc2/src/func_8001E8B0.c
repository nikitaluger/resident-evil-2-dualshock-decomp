/* identical to func_8001E8B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;
#define pESP D_800DCB88
extern ENEMY_WORK *D_800CFD88;
typedef struct { UCHAR Doordemo_flg; UCHAR Plight_flg; } GAME_WORK;
extern GAME_WORK D_800DF300;
#define Game D_800DF300
extern ATTACK_WORK D_800108D8;
#define Esp_aw_0e D_800108D8
extern ESP_WORK D_800D8CA8[];
#define Esp D_800D8CA8

void func_8005BA00(ULONG, VECTOR *);
ULONG func_80047098(VECTOR *, SHORT, ATTACK_WORK *, ULONG);
LONG func_8008D2AC(LONG);
LONG func_8005CD7C(LONG, LONG, LONG, LONG);
UCHAR func_8001CBE8(ULONG, SHORT, void *, SVECTOR *);
LONG func_80015FE8(VOID);
VOID func_8002C1A0(ULONG, ULONG, ULONG, ULONG);
VOID func_8002C324(ULONG);
VOID func_8002C2B0(ULONG, ULONG, ULONG, void *);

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

VOID func_8001E8B0(VOID)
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
        func_8005BA00(0x01100001, &tvec);
        pHit = D_800CFD88;
        func_80047098((VECTOR*)&pHit->Atd[0], pESP->DirY, &Aw, 0x3000E);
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
        dist = func_8008D2AC(tvec.vy * tvec.vy + func_8008D2AC(tvec.vx * tvec.vx + tvec.vz * tvec.vz) * func_8008D2AC(tvec.vx * tvec.vx + tvec.vz * tvec.vz));
        dir = func_8005CD7C(pESP->Pos_x, pESP->Pos_z, pHit->Atd[0].X, pHit->Atd[0].Z) - pESP->DirY;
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
            bRet = func_8001CBE8(0x06012600, (SHORT)dir, pESP->m, &svec);
            if (bRet < 0xFF)
            {
                pEsp = &Esp[bRet];
                pEsp->Cdir_x = (SHORT)((func_80015FE8() % 30) * 10 - 150);
                pEsp->Cdir_y = (SHORT)((func_80015FE8() % 50) * 40 - 1000);
                cdir_z = (func_80015FE8() % 20) * 30 + 824;
                pEsp->Cdir_z = (func_80015FE8() & 2) ? (SHORT)(cdir_z + (extra_z + ANGLE_180)) : (SHORT)(cdir_z + extra_z);
            }
            else
            {
                count = 0;
            }
            svec.vy += 432;
            svec.vx -= (SHORT)step_x;
        } while (count != 0);
        func_8002C1A0(0x100, 0, 7, 1);
        func_8002C2B0(0, 0x2000, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP1:
        func_8002C2B0(0, 0x1800, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP2:
        func_8002C2B0(0, 0x1600, 0x00808080, 0);
        break;
    case ESP_FLASH_OFF:
        func_8002C324(0);
        goto next;
    case ESP_FLASH_RESTART:
        func_8002C1A0(0x100, 0, 7, 1);
        func_8002C2B0(0, 0x1400, 0x00808080, 0);
        break;
    case ESP_FLASH_STEP5:
        func_8002C2B0(0, 0x1200, 0x00808080, 0);
        break;
    case ESP_FLASH_END:
        func_8002C324(0);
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
