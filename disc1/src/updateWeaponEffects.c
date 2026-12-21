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
    PARTS_W* pSin_parts_ptr;
} ENEMY_WORK;

#define ONE 4096
#define ANGLE_90 1024
#define ANGLE_180 2048
#define ANGLE_45 512
#define ESP_BIT(id, type, mag) (((id) << 24) | ((type) << 16) | (mag))
#define ESP_TYPE(move, clut) (((clut) << 3) + (move))
#define EspCall(id, move, clut, mag, dir_y, pmat, svec) espCall(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec)
#define EspCall3D(id, move, clut, mag, dir_y, pmat, svec, dsv) espSpawnEffectDirY(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec, dsv)

extern SHORT gPlayerFacingY;
int Rnd(void);
UCHAR espCall(ULONG, LONG, MATRIX*, SVECTOR*);
UCHAR espSpawnEffectDirY(ULONG, LONG, MATRIX*, SVECTOR*, SVECTOR*);
VOID setPlayerWeaponVibration(ENEMY_WORK*);

/**
 * Per-frame move handler for a player weapon: at fixed animation frames (Move_cnt % 3 and % 6) it
 * spawns ESP effects anchored to the weapon part's work matrix, occasionally adds a randomly spread
 * effect around the player's facing direction, and applies the weapon's controller vibration.
 */
VOID updateWeaponEffects(ENEMY_WORK* pEm)
{
    LONG spread;
    MATRIX* pWeaponMtx;
    PARTS_W* pParts;
    SVECTOR effectPos;
    SVECTOR effectRot;

    if ((ULONG)pEm->Move_cnt % 3 == 1)
    {
        pParts = pEm->pSin_parts_ptr;
        pWeaponMtx = &pParts[0xB].Workm;
        effectPos.vx = -200;
        effectPos.vy = 1230;
        effectPos.vz = 0;
        effectRot.vx = 0;
        effectRot.vy = -200;
        effectRot.vz = ANGLE_90;
        EspCall(0x01, 0, 0, ONE, 0, pWeaponMtx, &effectPos);
        EspCall(0x03, 4, 1, 0xA00, 0, pWeaponMtx, &effectPos);
        effectPos.vx = -150;
        effectPos.vy = 1490;
        EspCall3D(0x01, 7, 0, 0x5000, 0, pWeaponMtx, &effectPos, &effectRot);
        setPlayerWeaponVibration(pEm);
    }
    if ((ULONG)pEm->Move_cnt % 6 == 1)
    {
        pWeaponMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        effectPos.vx = -200;
        effectPos.vy = 400;
        effectPos.vz = 0;
        EspCall(0x03, 4, 1, 0x1200, 0, pWeaponMtx, &effectPos);
        if ((ULONG)pEm->Move_cnt % 6 == 1)
        {
            pParts = pEm->pSin_parts_ptr;
            effectPos.vy = 130;
            effectPos.vx = -200;
            effectPos.vz = 20;
            spread = Rnd();
            EspCall(0x02, 1, 0, 0xA00, (SHORT)(gPlayerFacingY + (ANGLE_180 + ANGLE_45) + (spread % 10) * 20), &pParts[0xB].Workm, &effectPos);
        }
    }
    return;
}
