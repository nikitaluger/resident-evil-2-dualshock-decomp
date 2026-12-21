/* identical to spawnEspSparkBurst in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

typedef struct ESP_WORK
{
    UCHAR Routine0, Routine1, Free0, Free1;
    USHORT Transx, Transy;
    SCHAR Add_x, Add_y, Add_z;
    UCHAR Free2;
    SHORT Speed_x, Speed_y, Speed_z;
    USHORT Free3, Free4, Free5;
    USHORT Be_flg;
    UCHAR Wk_no;
    SCHAR Padd0;
    UCHAR Id, Id2, Type, Mov_cnt, Anm_time, Anm_cnt;
    SHORT DirY, Mov_x, Mov_y, Mov_z;
    USHORT Tpage;
    SHORT Hot_x, Hot_y, Hot_z;
    USHORT Clut;
    SHORT Pos_x, Pos_y, Pos_z;
    USHORT Mag;
    SHORT Old_x, Old_y, Old_z;
    SHORT Padd1;
    SHORT Cdir_x, Cdir_y, Cdir_z;
    SHORT Padd2;
    SHORT m[3][3];
    SHORT Padd3;
    LONG t[3];
    MATRIX* pMat;
    ULONG* pAnmseq;
    ULONG* pSprg;
    ULONG* pMoveseq;
} ESP_WORK;

extern ESP_WORK* gEspWork;
#define pESP gEspWork
extern ESP_WORK D_800D8CF0[96];
#define Esp D_800D8CF0

#define ESP_BE_FREE 0
#define ESP_RTN_NONE 0
#define ESP_TYPE_CLUT 0xF8
#define ESP_TYPE_CLUT_SHIFT 3
#define ESP_ID_SHIFT 24
#define ESP_TYPE_SHIFT 16
#define ESP_BIT(id, type, mag) (((id) << ESP_ID_SHIFT) | ((type) << ESP_TYPE_SHIFT) | (mag))
#define ANGLE_360 4096

extern INT randByte(void);
#define Rnd() randByte()
extern UCHAR spawnEsp(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);
#define Esp_call3 spawnEsp
#define EspCall3T(id, type, mag, dir_y, pmat, svec) Esp_call3(ESP_BIT(id, type, mag), (LONG)(dir_y), (MATRIX*)(pmat), (SVECTOR*)(svec))

/**
 * Spawns six randomized spark particles in three upward-stepped pairs around the current ESP effect,
 * then clears and frees that ESP slot.
 */
VOID spawnEspSparkBurst(VOID)
{
    SVECTOR svec;   // spawn position (Hot_*); y is stepped by Mag/15 after each pair of sparks
    UCHAR type;     // Type with the low 3 bits cleared (spark variant base)
    LONG m15;       // Mag as LONG for the /15 y step between spark pairs
    ESP_WORK* self;

    type = (ULONG)pESP->Type & ESP_TYPE_CLUT;
    svec.vx = pESP->Hot_x;
    svec.vy = pESP->Hot_y;
    svec.vz = pESP->Hot_z;

    // the (SHORT) cast on each direction offset keeps its constant from being folded into DirY
    EspCall3T(0x1A, type, (LONG)(pESP->Mag * 0x3C) / 100 + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY - (SHORT)((Rnd() % 10) * 12 - 624)), (MATRIX*)pESP->pMat, &svec);
    EspCall3T(0x1A, type, (LONG)(pESP->Mag * 0x3C) / 100 + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY + (SHORT)((Rnd() % 10) * 12 + (ANGLE_360 - 624))), (MATRIX*)pESP->pMat, &svec);
    m15 = pESP->Mag;
    svec.vy += (SHORT)(m15 / 15);

    EspCall3T(0x1A, type, (LONG)(pESP->Mag * 0x50) / 100 + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY - (SHORT)((Rnd() % 10) * 12 - 624)), (MATRIX*)pESP->pMat, &svec);
    EspCall3T(0x1A, type, (LONG)(pESP->Mag * 0x50) / 100 + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY + (SHORT)((Rnd() % 10) * 12 + (ANGLE_360 - 624))), (MATRIX*)pESP->pMat, &svec);
    m15 = pESP->Mag;
    svec.vy += (SHORT)(m15 / 15);

    EspCall3T(0x1A, type, (LONG)pESP->Mag + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY - (SHORT)((Rnd() % 10) * 12 - 624)), (MATRIX*)pESP->pMat, &svec);
    EspCall3T(0x1A, type, (LONG)pESP->Mag + (Rnd() % 8) * 0x80, (SHORT)(pESP->DirY + (SHORT)((Rnd() % 10) * 12 + (ANGLE_360 - 624))), (MATRIX*)pESP->pMat, &svec);

    self = pESP;
    self->Routine1 = ESP_RTN_NONE;
    self->Routine0 = ESP_RTN_NONE;
    self->Be_flg = ESP_BE_FREE;
}

