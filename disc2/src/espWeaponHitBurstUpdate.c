/* identical to espWeaponHitBurstUpdate in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK* gEspWork;
extern ESP_WORK gEspWorkArray[96];
#define pESP gEspWork
#define Esp gEspWorkArray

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
#define EspCall3(id, move, clut, mag, dir_y, pmat, svec) spawnEsp(ESP_BIT(id, ESP_TYPE(move, clut), mag), (LONG)(dir_y), (pmat), (svec))

extern INT randByte(void);
#define Rnd() randByte()
extern VOID soundEffect(ULONG code, VECTOR* p);
#define SoundEffect(bank, no, mode, pVec) soundEffect(SE_STAD(bank, no, mode), (VECTOR*)(pVec))
extern ULONG CheckEnemyWeaponHit(VECTOR* pP, SHORT dir_y, ATTACK_WORK* pAtw, ULONG w_no);
#define Pos_em_at_ck CheckEnemyWeaponHit
extern UCHAR spawnEsp(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);

const ATTACK_WORK Esp_aw_30[2] =
{
    { -1200, 0, 600, 300 },   // 0 //
    { -600, 0, 300, 150 }     // 1 //
};

/**
 * Updates a weapon-hit ESP burst effect. On the first step it places the effect at the actor position,
 * plays the hit sound, tests enemy weapon collision (using a smaller box when the attack already
 * registered as hit), spawns spark/impact effects and random debris particles, then restores the adjusted
 * translation; on the next step it clears and frees the effect.
 */
VOID espWeaponHitBurstUpdate(VOID)
{
    VECTOR savedPos;           // saved t[] translation, written back at the end after its y is adjusted
    ATTACK_WORK_PAIR attackWork;   // both boxes, copied to the stack
    ESP_WORK* esp;

    attackWork = *(ATTACK_WORK_PAIR*)Esp_aw_30;
    esp = pESP;
    switch (esp->Free3)
    {
    case ESP_STEP_START:
        // t[] is saved in savedPos and written back at the end. the vy adjustments below change this saved copy,
        // not the position passed to Pos_em_at_ck
        savedPos.vx = esp->t[0];
        savedPos.vy = esp->t[1];
        savedPos.vz = esp->t[2];
        esp->t[0] = esp->Pos_x;
        esp->t[1] = esp->Pos_y;
        esp->t[2] = esp->Pos_z;
        esp->Free3 = ESP_STEP_1;
        esp->Be_flg = ESP_BE_ACTIVE;
        esp->Routine0 = ESP_RTN_NONE;
        pESP->Routine1 = ESP_RTN_30;
        SoundEffect(SE_BANK_ARMS, 0x12, SE_3D, (VECTOR*)pESP->t);
        if ((pESP->Be_flg & ESP_BE_HIT) == 0)
        {
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &attackWork.Tbl[0], 0x20000 | ITEM_10);
            savedPos.vy += 1800;
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &attackWork.Tbl[0], 0x20000 | ITEM_10);
            savedPos.vy += 1800;
            EspCall3(0x04, 4, 1, 0x2800, 0, (MATRIX*)pESP->m, NULL);
            EspCall3(0x04, 5, 3, 0x2700, 0, (MATRIX*)pESP->m, NULL);

            {
                UCHAR slot; // spawned slot, 0xFF = pool full

                slot = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 40), (MATRIX*)pESP->m, NULL);
                if (slot < 0xFF)
                {
                    Esp[slot].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[slot].Add_y += (CHAR)(Rnd() % 8);
                    Esp[slot].Padd2 = 1;
                }
            }
            {
                UCHAR slot; // spawned slot, 0xFF = pool full

                slot = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 80 + 400), (MATRIX*)pESP->m, NULL);
                if (slot < 0xFF)
                {
                    Esp[slot].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[slot].Add_y += (CHAR)(Rnd() % 8);
                    Esp[slot].Padd2 = 1;
                }
            }
            {
                UCHAR slot; // spawned slot, 0xFF = pool full

                slot = EspCall3(0x05, 5, 0, ((ULONG)(Rnd() % 8)) * 0x300 + 0x1C00, (SHORT)(pESP->DirY + Rnd() % 80 - 400), (MATRIX*)pESP->m, NULL);
                if (slot < 0xFF)
                {
                    Esp[slot].Speed_x += (SHORT)(Rnd() % 25);
                    Esp[slot].Add_y += (CHAR)(Rnd() % 8);
                    Esp[slot].Padd2 = 1;
                }
            }
        }
        else
        {
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &attackWork.Tbl[1], 0x20000 | ITEM_10);
            savedPos.vy -= 1800;
            Pos_em_at_ck((VECTOR*)pESP->t, pESP->DirY, &attackWork.Tbl[1], 0x20000 | ITEM_10);
            savedPos.vy += 1800;
            EspCall3(0x04, 4, 1, 0x2800, 0, (MATRIX*)pESP->m, NULL);
            EspCall3(0x04, 5, 3, 0x2700, 0, (MATRIX*)pESP->m, NULL);
        }
        pESP->t[0] = savedPos.vx;
        pESP->t[1] = savedPos.vy;
        pESP->t[2] = savedPos.vz;
        break;
    case ESP_STEP_1:
        esp->Routine1 = ESP_RTN_NONE;
        esp->Routine0 = ESP_RTN_NONE;
        esp->Be_flg = ESP_BE_FREE;
        break;
    }
}
