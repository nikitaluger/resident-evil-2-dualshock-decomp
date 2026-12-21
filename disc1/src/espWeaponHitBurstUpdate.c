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
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

typedef struct ATTACK_WORK
{
    SHORT Off_x;
    SHORT Off_z;
    SHORT R_x;
    SHORT Half_R_z;
} ATTACK_WORK;

typedef struct ATTACK_WORK_PAIR
{
    ATTACK_WORK Tbl[2];
} ATTACK_WORK_PAIR;

typedef struct ESP_WORK
{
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
    MATRIX* pMat;
    ULONG* pAnmseq;
    ULONG* pSprg;
    ULONG* pMoveseq;
} ESP_WORK;

extern ESP_WORK* gEspCurrent;
extern ESP_WORK gEspSlots[96];
#define pESP gEspCurrent
#define Esp gEspSlots

#define ESP_BE_HIT 0x0080
#define ESP_BE_ACTIVE 0x8000
#define ESP_BE_FREE 0
#define ESP_RTN_NONE 0
#define ESP_RTN_30 0x30
#define ESP_STEP_START 0
#define ESP_STEP_1 1
#define SE_BANK_SFT 24
#define SE_NO_SFT 16
#define SE_BANK(bank) ((bank) << SE_BANK_SFT)
#define SE_NO(no) ((no) << SE_NO_SFT)
#define SE_STAD(bank, no, mode) (SE_BANK(bank) | SE_NO(no) | (mode))
#define SE_BANK_ARMS 1
#define SE_3D 1
#define ITEM_10 10
#define ONE 4096
#define ESP_ID_SHIFT 24
#define ESP_TYPE_SHIFT 16
#define ESP_BIT(id, type, mag) (((id) << ESP_ID_SHIFT) | ((type) << ESP_TYPE_SHIFT) | (mag))
#define ESP_TYPE_CLUT_SHIFT 3
#define ESP_TYPE(move, clut) (((clut) << ESP_TYPE_CLUT_SHIFT) + (move))
#define EspCall3(id, move, clut, mag, dir_y, pmat, svec) spawnEspEffect(ESP_BIT(id, ESP_TYPE(move, clut), mag), (LONG)(dir_y), (pmat), (svec))

extern INT Rnd(void);
#define Rnd() Rnd()
extern VOID stageSoundEffect(ULONG code, VECTOR* p);
#define SoundEffect(bank, no, mode, pVec) stageSoundEffect(SE_STAD(bank, no, mode), (VECTOR*)(pVec))
extern ULONG checkEnemyWeaponHit(VECTOR* pP, SHORT dir_y, ATTACK_WORK* pAtw, ULONG w_no);
#define Pos_em_at_ck checkEnemyWeaponHit
extern UCHAR spawnEspEffect(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);

const ATTACK_WORK Esp_aw_30[2] =
{
    { -1200, 0, 600, 300 },   // 0 //
    { -600, 0, 300, 150 }     // 1 //
};

/**
 * Updates a weapon impact ESP effect: positions the hit test, plays the impact sound, spawns burst
 * particles, applies enemy weapon hit checks, then cleans up the effect slot on the next step.
 */
VOID espWeaponHitBurstUpdate(VOID)
{
    VECTOR tvec;           // saved t[] translation, written back at the end after its y is adjusted
    ATTACK_WORK_PAIR Aw;   // both boxes, copied to the stack
    ESP_WORK* pEsp;

    Aw = *(ATTACK_WORK_PAIR*)Esp_aw_30;
    pEsp = pESP;
    switch (pEsp->Free3)
    {
    case ESP_STEP_START:
        // t[] is saved in tvec and written back at the end. the vy adjustments below change this saved copy,
        // not the position passed to Pos_em_at_ck
        tvec.vx = pEsp->t[0];
        tvec.vy = pEsp->t[1];
        tvec.vz = pEsp->t[2];
        pEsp->t[0] = pEsp->Pos_x;
        pEsp->t[1] = pEsp->Pos_y;
        pEsp->t[2] = pEsp->Pos_z;
        pEsp->Free3 = ESP_STEP_1;
        pEsp->Be_flg = ESP_BE_ACTIVE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pESP->Routine1 = ESP_RTN_30;
        SoundEffect(SE_BANK_ARMS, 0x12, SE_3D, (VECTOR*)pESP->t);
        if ((pESP->Be_flg & ESP_BE_HIT) == 0)
        {
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[0], 0x20000 | ITEM_10);
            tvec.vy += 1800;
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[0], 0x20000 | ITEM_10);
            tvec.vy += 1800;
            EspCall3(0x04, 4, 1, 0x2800, 0, (MATRIX*)pESP->m, NULL);
            EspCall3(0x04, 5, 3, 0x2700, 0, (MATRIX*)pESP->m, NULL);

            {
                UCHAR ret; // spawned slot, 0xFF = pool full

                ret = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 40), (MATRIX*)pESP->m, NULL);
                if (ret < 0xFF)
                {
                    Esp[ret].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[ret].Add_y += (CHAR)(Rnd() % 8);
                    Esp[ret].Padd2 = 1;
                }
            }
            {
                UCHAR ret; // spawned slot, 0xFF = pool full

                ret = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 80 + 400), (MATRIX*)pESP->m, NULL);
                if (ret < 0xFF)
                {
                    Esp[ret].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[ret].Add_y += (CHAR)(Rnd() % 8);
                    Esp[ret].Padd2 = 1;
                }
            }
            {
                UCHAR ret; // spawned slot, 0xFF = pool full

                ret = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 80 - 400), (MATRIX*)pESP->m, NULL);
                if (ret < 0xFF)
                {
                    Esp[ret].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[ret].Add_y += (CHAR)(Rnd() % 8);
                    Esp[ret].Padd2 = 1;
                }
            }
        }
        else
        {
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[1], 0x20000 | ITEM_10);
            tvec.vy -= 1800;
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &Aw.Tbl[1], 0x20000 | ITEM_10);
            tvec.vy += 1800;
            EspCall3(0x04, 4, 1, 0x2800, 0, (MATRIX*)pESP->m, NULL);
            EspCall3(0x04, 5, 3, 0x2700, 0, (MATRIX*)pESP->m, NULL);
        }
        pESP->t[0] = tvec.vx;
        pESP->t[1] = tvec.vy;
        pESP->t[2] = tvec.vz;
        break;
    case ESP_STEP_1:
        pEsp->Routine1 = ESP_RTN_NONE;
        pEsp->Routine0 = ESP_RTN_NONE;
        pEsp->Be_flg = ESP_BE_FREE;
        break;
    }
}

