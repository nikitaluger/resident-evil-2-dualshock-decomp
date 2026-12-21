typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef unsigned int UINT;
typedef int INT;
typedef char CHAR;
#define VOID void

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

typedef struct PARTS_W
{
    ULONG Be_flg;
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
    UCHAR Parts_no;
    SCHAR Timer1;
    CHAR Timer2;
    UCHAR Sabun_flg;
    SHORT Rot_x;
    SHORT Rot_y;
    SHORT Rot_z;
    SHORT Sabun_cnt0;
    SHORT Timer0;
    SHORT Timer3;
    ULONG* pSa_dat_head;
    SHORT Size_x;
    SHORT Size_y;
    SHORT Size_z;
    SHORT dummy03;
    ULONG* pOya_parts;
    SHORT Free[10];
} PARTS_W;

typedef struct ENEMY_WORK
{
    UCHAR pad0[0x14D];
    UCHAR Move_cnt;
    UCHAR pad14e[0x198 - 0x14E];
    PARTS_W* pParts;
} ENEMY_WORK;

#define ONE 4096
#define ANGLE_90 1024
#define ANGLE_180 2048
#define ANGLE_45 512
#define ESP_BIT(id, type, mag) (((id) << 24) | ((type) << 16) | (mag))
#define ESP_TYPE(move, clut) (((clut) << 3) + (move))
#define EspCall(id, move, clut, mag, dir_y, pmat, svec) espCall(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec)
#define EspCall3D(id, move, clut, mag, dir_y, pmat, svec, dsv) espSpawnEffectDirY(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec, dsv)

extern SHORT gPlayerCdirY;
int randByte(void);
UCHAR espCall(ULONG, LONG, MATRIX*, SVECTOR*);
UCHAR espSpawnEffectDirY(ULONG, LONG, MATRIX*, SVECTOR*, SVECTOR*);
void startPadVibration(ENEMY_WORK*);

/**
 * Spawns the ESP effects tied to an enemy's move animation: at fixed
 * Move_cnt values it emits spark/gore particles from parts slot 0xB's
 * world matrix (some aimed around the player direction), and kicks a
 * controller vibration at the start of each 3-step cycle.
 */
VOID spawnEnemyMoveEffects(ENEMY_WORK* pEnemy)
{
    LONG rnd;
    MATRIX* pMtx;
    PARTS_W* pParts;
    SVECTOR espPos;
    SVECTOR espRot;

    if ((ULONG)pEnemy->Move_cnt % 3 == 1)
    {
        pParts = pEnemy->pParts;
        pMtx = &pParts[0xB].Workm;
        espPos.vx = -200;
        espPos.vy = 1230;
        espPos.vz = 0;
        espRot.vx = 0;
        espRot.vy = -200;
        espRot.vz = ANGLE_90;
        EspCall(0x01, 0, 0, ONE, 0, pMtx, &espPos);
        EspCall(0x03, 4, 1, 0xA00, 0, pMtx, &espPos);
        espPos.vx = -150;
        espPos.vy = 1490;
        EspCall3D(0x01, 7, 0, 0x5000, 0, pMtx, &espPos, &espRot);
        startPadVibration(pEnemy);
    }
    if ((ULONG)pEnemy->Move_cnt % 6 == 1)
    {
        pMtx = &pEnemy->pParts[0xB].Workm;
        espPos.vx = -200;
        espPos.vy = 400;
        espPos.vz = 0;
        EspCall(0x03, 4, 1, 0x1200, 0, pMtx, &espPos);
        if ((ULONG)pEnemy->Move_cnt % 6 == 1)
        {
            pParts = pEnemy->pParts;
            espPos.vy = 130;
            espPos.vx = -200;
            espPos.vz = 20;
            rnd = randByte();
            EspCall(0x02, 1, 0, 0xA00, (SHORT)(gPlayerCdirY + (ANGLE_180 + ANGLE_45) + (rnd % 10) * 20), &pParts[0xB].Workm, &espPos);
        }
    }
    return;
}
