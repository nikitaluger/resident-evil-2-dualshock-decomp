/* identical to func_80045648 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
#define EspCall(id, move, clut, mag, dir_y, pmat, svec) func_8001BF10(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec)
#define EspCall3D(id, move, clut, mag, dir_y, pmat, svec, dsv) func_8001C224(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec, dsv)

extern SHORT D_800CFC26;
int func_80015FE8(void);
UCHAR func_8001BF10(ULONG, LONG, MATRIX*, SVECTOR*);
UCHAR func_8001C224(ULONG, LONG, MATRIX*, SVECTOR*, SVECTOR*);
VOID func_80043D08(ENEMY_WORK*);

VOID func_80045620(ENEMY_WORK* pEm)
{
    LONG rnd_r;
    MATRIX* pMtx;
    PARTS_W* pP_ptr;
    SVECTOR esp_vec;
    SVECTOR esp_rot;

    if ((ULONG)pEm->Move_cnt % 3 == 1)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        pMtx = &pP_ptr[0xB].Workm;
        esp_vec.vx = -200;
        esp_vec.vy = 1230;
        esp_vec.vz = 0;
        esp_rot.vx = 0;
        esp_rot.vy = -200;
        esp_rot.vz = ANGLE_90;
        EspCall(0x01, 0, 0, ONE, 0, pMtx, &esp_vec);
        EspCall(0x03, 4, 1, 0xA00, 0, pMtx, &esp_vec);
        esp_vec.vx = -150;
        esp_vec.vy = 1490;
        EspCall3D(0x01, 7, 0, 0x5000, 0, pMtx, &esp_vec, &esp_rot);
        func_80043D08(pEm);
    }
    if ((ULONG)pEm->Move_cnt % 6 == 1)
    {
        pMtx = &pEm->pSin_parts_ptr[0xB].Workm;
        esp_vec.vx = -200;
        esp_vec.vy = 400;
        esp_vec.vz = 0;
        EspCall(0x03, 4, 1, 0x1200, 0, pMtx, &esp_vec);
        if ((ULONG)pEm->Move_cnt % 6 == 1)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            esp_vec.vy = 130;
            esp_vec.vx = -200;
            esp_vec.vz = 20;
            rnd_r = func_80015FE8();
            EspCall(0x02, 1, 0, 0xA00, (SHORT)(D_800CFC26 + (ANGLE_180 + ANGLE_45) + (rnd_r % 10) * 20), &pP_ptr[0xB].Workm, &esp_vec);
        }
    }
    return;
}
