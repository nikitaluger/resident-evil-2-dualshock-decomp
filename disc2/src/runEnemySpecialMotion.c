/* identical to func_80067984 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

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

typedef struct MODEL_WORK { UCHAR pad[4]; } MODEL_WORK;
typedef struct MATRIX { UCHAR pad[0x20]; } MATRIX;
typedef struct SVECTOR { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct SA_BLK { SHORT Weight; SHORT Hi; } SA_BLK;
typedef struct SA_HEAD { ULONG Hdr[3]; SA_BLK Blk[2]; } SA_HEAD;
typedef struct PARTS_W
{
    ULONG Be_flg;
    ULONG Attribute;
    UCHAR pad1[0x48 - 8];
    MATRIX Workm;
    UCHAR pad2[0x88 - 0x68];
    SA_HEAD* pSa_dat_head;
    UCHAR pad3[0xAC - 0x8C];
} PARTS_W;
typedef struct ENEMY_WORK
{
    UCHAR pad0[6];
    UCHAR Routine_2;
    UCHAR pad1[0x76 - 7];
    SHORT Cdir_y;
    UCHAR pad2[0x104 - 0x78];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR pad3[0x14C - 0x106];
    UCHAR Move_no;
    UCHAR Move_cnt;
    UCHAR Hokan_flg;
    UCHAR Mplay_flg;
    UCHAR pad4[0x158 - 0x150];
    SHORT Timer0;
    UCHAR pad5[0x16A - 0x15A];
    CHAR Timer2;
    SCHAR Timer3;
    UCHAR pad6[0x190 - 0x16C];
    ULONG* pRoom_kan_t_ptr;
    ULONG* pRoom_seq_t_ptr;
    PARTS_W* pSin_parts_ptr;
} ENEMY_WORK;
typedef struct GLOBAL
{
    UCHAR pad0[0x3C2C];
    ENEMY_WORK* pEnemy[4];
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork

#define RNO_INIT 0
#define SPL_SP_MOTION 1
#define SPL_SP_TIMER_START 2
#define SPL_SP_TIMER 3
#define SPL_SP_DONE 4
#define SPL_SP_SLOT3_CUE 5
#define PL_HOKAN_NORMAL 7
#define PL_HOKAN_LONG 15
#define PARTS_BE_PRESENT 1
#define ONE 4096
#define ANGLE_180 0x800
#define JOINT_FWD 0

#define MOVE_WORD(no, cnt, hokan) (((hokan) << 16) + ((cnt) << 8) + (no))
#define SET_MOVE_WORD(p, word) (*(ULONG*)&(p)->Move_no = (word))
#define SetMove(p, no, cnt, hokan) SET_MOVE_WORD((p), MOVE_WORD((no), (cnt), (hokan)))

#define ESP_ID_SHIFT 24
#define ESP_TYPE_SHIFT 16
#define ESP_TYPE_CLUT_SHIFT 3
#define ESP_TYPE(move, clut) (((clut) << ESP_TYPE_CLUT_SHIFT) + (move))
#define ESP_BIT(id, type, mag) (((id) << ESP_ID_SHIFT) | ((type) << ESP_TYPE_SHIFT) | (mag))
#define EspCall(id, move, clut, mag, dir_y, pmat, svec) espCall(ESP_BIT((id), ESP_TYPE((move), (clut)), (mag)), (dir_y), (pmat), (svec))
#define JointMove(pEm, Kan, Seq, dir, rate) advanceAnimationFrame((pEm), (Kan), (Seq), ((rate) | ((dir) << 16)))
#define Sa_parts_allmv applySaDataToParts
#define Texture_Move textureMoveAll
#define Texture_Move_GT3 textureMoveGt3
#define Texture_Move_GT4 textureMoveGt4

extern VOID applySaDataToParts(ENEMY_WORK*, PARTS_W*);
extern VOID espCall(ULONG, LONG, MATRIX*, SVECTOR*);
extern VOID textureMoveAll(MODEL_WORK*, ULONG, ULONG, ULONG);
extern VOID textureMoveGt3(MODEL_WORK*, ULONG, ULONG, ULONG, UCHAR*);
extern VOID textureMoveGt4(MODEL_WORK*, ULONG, ULONG, ULONG, UCHAR*);
extern LONG advanceAnimationFrame(ENEMY_WORK*, ULONG, ULONG, ULONG);

/**
 * Runs one enemy's special appearance motion each frame: initialises the blend weights and offset
 * effects, animates them while the move plays, swaps the mouth/neck/eye textures at fixed frames, and
 * advances the joint animation. The state machine ends in a done state once the motion has finished.
 */
VOID runEnemySpecialMotion(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part being updated
    SVECTOR Sv0;                 // EspCall offset
    // polygon lists (count byte, then indices) for Texture_Move_GT3/GT4: Kuchi mouth, Kubi neck, Me eye
    UCHAR Kuchi3[26] =
    {
        0x19,    // 0 //
        0x04,    // 1 //
        0x05,    // 2 //
        0x06,    // 3 //
        0x07,    // 4 //
        0x08,    // 5 //
        0x09,    // 6 //
        0x0A,    // 7 //
        0x0B,    // 8 //
        0x10,    // 9 //
        0x12,    // 10 //
        0x13,    // 11 //
        0x16,    // 12 //
        0x21,    // 13 //
        0x22,    // 14 //
        0x23,    // 15 //
        0x25,    // 16 //
        0x28,    // 17 //
        0x29,    // 18 //
        0x2C,    // 19 //
        0x34,    // 20 //
        0x35,    // 21 //
        0x36,    // 22 //
        0x37,    // 23 //
        0x38,    // 24 //
        0x39,    // 25 //
    };
    UCHAR Kuchi4[6] =
    {
        0x05,    // 0 //
        0x12,    // 1 //
        0x13,    // 2 //
        0x14,    // 3 //
        0x15,    // 4 //
        0x2D,    // 5 //
    };
    UCHAR Kubi3[4] =
    {
        0x03,    // 0 //
        0x0D,    // 1 //
        0x0E,    // 2 //
        0x17,    // 3 //
    };
    UCHAR Kubi4[5] =
    {
        0x04,    // 0 //
        0x08,    // 1 //
        0x19,    // 2 //
        0x24,    // 3 //
        0x32,    // 4 //
    };
    UCHAR Me3[9] =
    {
        0x08,    // 0 //
        0x11,    // 1 //
        0x14,    // 2 //
        0x1C,    // 3 //
        0x27,    // 4 //
        0x2A,    // 5 //
        0x31,    // 6 //
        0x32,    // 7 //
        0x33,    // 8 //
    };
    UCHAR Me4[14] =
    {
        0x0D,    // 0 //
        0x05,    // 1 //
        0x0C,    // 2 //
        0x0D,    // 3 //
        0x0E,    // 4 //
        0x18,    // 5 //
        0x28,    // 6 //
        0x29,    // 7 //
        0x2F,    // 8 //
        0x30,    // 9 //
        0x33,    // 10 //
        0x34,    // 11 //
        0x36,    // 12 //
        0x37,    // 13 //
    };
    ULONG Tmr;            // Timer2 before the decrement
    ULONG* Kan_t_ptr;     // room kan table for JointMove
    ULONG* Seq_t_ptr;     // room seq table for JointMove

    Kan_t_ptr = pEm->pRoom_kan_t_ptr;
    Seq_t_ptr = pEm->pRoom_seq_t_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, PL_HOKAN_LONG);
        pEm->Routine_2 = SPL_SP_MOTION;
        pEm->pSin_parts_ptr[0xF].Be_flg |= PARTS_BE_PRESENT;
        pP_ptr = pEm->pSin_parts_ptr;
        ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight = 512;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 0xF;
        ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight = 512;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.vx = 200;
        Sv0.vy = -400;
        Sv0.vz = -200;
        EspCall(0x00, 0, 0, 6000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        Sv0.vx = 150;
        Sv0.vy = -350;
        Sv0.vz = -200;
        EspCall(0x00, 0, 0, 6000, pEm->Cdir_y + ANGLE_180, &pP_ptr->Workm, &Sv0);
        pEm->Timer0 = 0;
        pEm->Timer2 = 5;
        pEm->Timer3 = 0;
        // fall through
    case SPL_SP_MOTION:
        if (pEm->Move_cnt < 0x2A)
        {
            if ((pEm->Move_cnt & 3) == 0)
            {
                pP_ptr = pEm->pSin_parts_ptr;
                Sv0.vx = 200;
                Sv0.vy = pEm->Timer0 * 30 - 400;
                Sv0.vz = pEm->Timer0 * 15 - 200;
                EspCall(0x00, 1, 0, 0xBB8, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vx = 100;
                Sv0.vy = pEm->Timer0 * 25 - 350;
                Sv0.vz = pEm->Timer0 * 15 - 200;
                EspCall(0x00, 0, 0, 5000, pEm->Cdir_y + ANGLE_180, &pP_ptr->Workm, &Sv0);
                pEm->Timer0++;
            }
            if (pEm->Move_cnt < 0x2A)
            {
                if ((SCHAR)pEm->Timer2 >= 4)    // Timer2 is read as a signed byte
                {
                    pP_ptr = pEm->pSin_parts_ptr;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight += 200;
                    Sa_parts_allmv(pEm, pP_ptr);
                    pP_ptr = pEm->pSin_parts_ptr + 0xF;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight += 200;
                    Sa_parts_allmv(pEm, pP_ptr);
                }
                else
                {
                    pP_ptr = pEm->pSin_parts_ptr;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight -= 80;
                    Sa_parts_allmv(pEm, pP_ptr);
                    pP_ptr = pEm->pSin_parts_ptr + 0xF;
                    ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight -= 80;
                    Sa_parts_allmv(pEm, pP_ptr);
                }
                // Timer2 counts down and reloads 5 after 0
                Tmr = pEm->Timer2;
                pEm->Timer2 = Tmr - 1;
                if (Tmr == 0)
                {
                    pEm->Timer2 = 5;
                }
            }
        }
        if (pEm->Move_cnt == 0x28)
        {
            Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
            pP_ptr = pEm->pSin_parts_ptr;
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
        }
        if (pEm->Move_cnt == 0x32)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Texture_Move_GT3((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x850000, pEm->Clut + 482, Kuchi3);
            Texture_Move_GT4((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x850000, pEm->Clut + 482, Kuchi4);
            Texture_Move_GT3((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x50, pEm->Clut + 482, Kubi3);
            Texture_Move_GT4((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x50, pEm->Clut + 482, Kubi4);
            Texture_Move_GT3((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x380044, pEm->Clut + 482, Me3);
            Texture_Move_GT4((MODEL_WORK*)&pP_ptr[8].Attribute, pEm->Tpage + 2, 0x380044, pEm->Clut + 482, Me4);
            Texture_Move((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
        }
        if ((0x32 < pEm->Move_cnt) && (pEm->Timer3 == 0))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight += 200;
            if (ONE < ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight)
            {
                ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight = ONE;
                pEm->Timer3 = 1;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 0xF;
            ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight += 200;
            if (ONE < ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight)
            {
                ((SA_HEAD*)pP_ptr->pSa_dat_head)->Blk[0].Weight = ONE;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if (pEm->Move_cnt >= 0x24 && pEm->Move_cnt <= 0x36 && ((pEm->Move_cnt & 3) == 0))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, 2, 0, 0x1770, pEm->Cdir_y, &pP_ptr->Workm, NULL);
        }
        if (pEm->Move_cnt == 70)
        {
            G.pEnemy[3]->Routine_2 = SPL_SP_SLOT3_CUE;
        }
        pEm->Routine_2 += (CHAR)JointMove(pEm, (ULONG)Kan_t_ptr, (ULONG)Seq_t_ptr, JOINT_FWD, 0x100);
        break;
    case SPL_SP_TIMER_START:
        pEm->Timer0 = 150;
        pEm->Routine_2 = SPL_SP_TIMER;
        break;
    case SPL_SP_TIMER:
    case SPL_SP_DONE:
    default:
        break;
    }
}
