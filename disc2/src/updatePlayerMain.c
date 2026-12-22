/* identical to func_8003BFAC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
#define VOID void
typedef unsigned int BOOL;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct PARTS_W { UCHAR pad[0x70]; ULONG Poly_rgb; } PARTS_W;
typedef struct ENEMY_WORK
{
    UCHAR pad0[4];
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR pad1[0x76 - 0x9];
    SHORT Cdir_y;
    UCHAR pad2[0x108 - 0x78];
    ULONG* pKan_t_ptr;
    UCHAR pad3[0x10E - 0x10C];
    USHORT Type;
    UCHAR pad4[0x14D - 0x110];
    UCHAR Move_cnt;
    UCHAR pad5[0x156 - 0x14E];
    SHORT Life;
    UCHAR pad6[0x162 - 0x158];
    SHORT Max_life;
    UCHAR pad7[0x17C - 0x164];
    ULONG* pSeq_t_ptr;
    UCHAR pad8[0x198 - 0x180];
    PARTS_W* pSin_parts_ptr;
    UCHAR pad9[0x1D3 - 0x19C];
    UCHAR Damage_cnt;
} ENEMY_WORK;
typedef struct PLAYER_PART
{
    UCHAR pad[0x3C28 - 0x3A18];
    USHORT Poison_timer;
    UCHAR Poison_down;
} PLAYER_PART;
typedef struct GLOBAL
{
    UCHAR pad0[0x39F0];
    ULONG Status_flg;
    ULONG Stop_flg;
    UCHAR pad1[0x3A0E - 0x39F8];
    USHORT Room_player_flg;
    UCHAR pad2[0x3A18 - 0x3A10];
    PLAYER_PART Player;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
extern UCHAR gPlPoisonTint;
#define Pl_poison_tint gPlPoisonTint
typedef VOID (*PL_FUNC)(ENEMY_WORK*, ULONG, ULONG);
extern PL_FUNC gPlayerRoutine0Table[];
#define Pl_routine_0 gPlayerRoutine0Table
#define PL_TBL_FN(tbl, idx) (((PL_FUNC*)&(tbl))[idx])
#define StopFlag(mask) (G.Stop_flg & (mask))
#define STOP_PL (1UL << 31)
#define STAT_BG_HOLD (1UL << 7)
#define ROOM_PF_STATE_A (1U << 0)
#define ROOM_PF_STATE_B (1U << 1)
#define ROOM_PF_LOUD_STEP (1U << 2)
#define ROOM_PF_WEAPON_A (1U << 3)
#define ROOM_PF_WEAPON_B (1U << 4)
#define PLD_0D 0x0D
#define DAMAGE_CNT_MASK 0x7F
#define PL_TYPE_WEP_MASK 0x0FFF
#define PlWeapon(pPl) ((pPl)->Type & PL_TYPE_WEP_MASK)
#define ITEM_12 12
#define DIV_S(res, num, den) ((res) = (num) / (den))
VOID plUpdateNeckTarget(ENEMY_WORK*, ULONG, SHORT);
VOID UpdatePartsNeckAim(ENEMY_WORK*, SHORT);
VOID updatePlayerBowProjectiles(ENEMY_WORK*);
VOID updatePartSwingAnimation(ENEMY_WORK*);
VOID doorPartRotationUpdate(ENEMY_WORK*);
VOID updatePartsBounce(ENEMY_WORK*);
/**
 * Per-frame update for the player character: clears the per-room player flags, applies poison damage
 * and tints the model polygons by remaining life, then dispatches the current action routine and
 * updates the neck aim, weapon and body parts. Called with the player work embedded in gGpuWork.
 */
VOID updatePlayerMain(ENEMY_WORK* pEm)
{
    BOOL tick;           // true on the frame the poison countdown (Poison_down) expires
    INT Life;            // Life scaled by 1 << 15 for the fixed-point divide
    UINT life_col;       // life fraction, 0x80 at full life, used as the green and blue channels
    INT Max_life;
    PARTS_W* pParts;
    SVECTOR unused_vec;  // unused; reserves a stack slot

    (VOID)unused_vec;
    if (StopFlag(STOP_PL))
    {
        return;
    }
    G.Status_flg &= ~STAT_BG_HOLD;
    G.Room_player_flg &= ~(ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_A | ROOM_PF_WEAPON_B);
    if ((pEm->Damage_cnt & DAMAGE_CNT_MASK) != 0)
    {
        pEm->Damage_cnt--;
    }
    if (pEm->Id == PLD_0D)
    {
        Max_life = (INT)pEm->Max_life;
        Life = (INT)pEm->Life << 0xF;
        pParts = pEm->pSin_parts_ptr;
        {
            INT q;    // quotient of the DIV_S life ratio
            DIV_S(q, Life, Max_life);
            life_col = (UINT)q >> 8;
        }
        pParts->Poly_rgb = (life_col << 0x10 | life_col << 8) + 0x80;
        if (pEm->Life < 0)
        {
            pParts->Poly_rgb = 0x80;
        }
        // poison tint rises to 0x40 while poisoned, fades otherwise
        if (G.Player.Poison_timer != 0)
        {
            if ((pEm->Move_cnt & 1) == 0)
            {
                Pl_poison_tint++;
            }
            if (0x40 < Pl_poison_tint)
            {
                Pl_poison_tint = 0x40;
            }
        }
        else if ((Pl_poison_tint != 0) && ((pEm->Move_cnt & 1) == 0))
        {
            Pl_poison_tint--;
        }
        pParts->Poly_rgb = pParts->Poly_rgb + (UINT)Pl_poison_tint * 0x10000;
    }
    if (G.Player.Poison_timer != 0)
    {
        tick = (G.Player.Poison_down == 0);
        G.Player.Poison_down = G.Player.Poison_down + -1;
        if (tick)
        {
            G.Player.Poison_down = 30;
            if (1 < pEm->Life)
            {
                pEm->Life--;
            }
        }
    }
    PL_TBL_FN(Pl_routine_0, pEm->Routine_0)(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr);
    plUpdateNeckTarget(pEm, 7000, 1500);
    UpdatePartsNeckAim(pEm, pEm->Cdir_y);
    if (PlWeapon(pEm) == ITEM_12)
    {
        updatePlayerBowProjectiles(pEm);
    }
    updatePartSwingAnimation(pEm);
    doorPartRotationUpdate(pEm);
    updatePartsBounce(pEm);
    return;
}
