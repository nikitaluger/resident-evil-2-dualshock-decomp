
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

typedef struct ENEMY_WORK
{
    UCHAR pad0[6];
    UCHAR Routine_2;
    UCHAR pad1[0x76 - 7];
    SHORT Cdir_y;
    UCHAR pad2[0x14E - 0x78];
    UCHAR Hokan_flg;
    UCHAR pad3[0x178 - 0x14F];
    ULONG* pNow_seq;
    UCHAR pad4[0x1CC - 0x17C];
    USHORT Sce_flg;
    UCHAR pad5[0x1D4 - 0x1CE];
    SHORT Sce_free0;
    SHORT Sce_free1;
    UCHAR pad6[4];
} ENEMY_WORK;
typedef struct GLOBAL
{
    UCHAR pad0[0x3A0E];
    USHORT Room_player_flg;
} GLOBAL;

extern GLOBAL gGame;
#define G gGame

#define RNO_INIT 0
#define SPL_SCE_PLAY 1
#define SPL_SCE_END 2
#define SCE_FLG_LOOP_ON (1UL << 2)
#define SCE_FLG_DOUBLE_SPEED (1UL << 3)
#define SCE_FLG_NO_HOKAN (1UL << 6)
#define SCE_FLG_REVERSE (1UL << 7)
#define SCE_FLG_SPD_INIT (1UL << 8)
#define PL_HOKAN_NONE 0
#define PL_HOKAN_NORMAL 7
#define PARTS_FOOT_R 4
#define SEQ_STEP_FOOT 0x00002000
#define SEQ_STEP_FOOT_SFT 13
#define SEQ_STEP 0x00004000
#define STEP_WALK 0
#define ROOM_PF_STATE_B 2
#define JOINT_FWD 0

#define MoveFlag(pEm, mask) ((*(pEm)->pNow_seq) & (mask))
#define MoveStepFoot(pEm) (MoveFlag((pEm), SEQ_STEP_FOOT) >> SEQ_STEP_FOOT_SFT)
#define PartsFoot(foot) (((foot) * 3) + PARTS_FOOT_R)
#define PartsFootMv(pEm) PartsFoot(MoveStepFoot(pEm))
#define JointMove(pEm, Kan, Seq, dir, rate) updateMotionSequence((pEm), (Kan), (Seq), ((rate) | ((dir) << 16)))
#define Spd_get updateMotionVelocity
#define Snd_se_walk playFootstepSE
#define Add_speedXYZ moveByFacing3D

extern VOID updateMotionVelocity(ENEMY_WORK*, ULONG, ULONG, ULONG);
extern VOID playFootstepSE(ULONG, ULONG, ENEMY_WORK*);
extern LONG updateMotionSequence(ENEMY_WORK*, ULONG, ULONG, ULONG);
extern VOID moveByFacing3D(ENEMY_WORK*, LONG, LONG);

/**
 * Drives the player's special-scene motion: on init it selects the hokan (interpolation) mode and
 * initialises speed, then each frame plays footstep SEs, updates motion velocity and steps the motion
 * sequence (twice at double speed), ending or looping the scene when the sequence finishes.
 */
VOID updatePlayerSpecialMotion(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = SPL_SCE_PLAY;
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        if ((pEm->Sce_flg & SCE_FLG_NO_HOKAN) != 0)
        {
            pEm->Hokan_flg = PL_HOKAN_NONE;
        }
        if ((pEm->Sce_flg & SCE_FLG_SPD_INIT) != 0)
        {
            Spd_get(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE);
        }
        // fall through
    case SPL_SCE_PLAY:
        if (MoveFlag(pEm, SEQ_STEP))
        {
            Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
            G.Room_player_flg |= ROOM_PF_STATE_B;
        }
        Spd_get(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE);
        if (JointMove(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE, 0x200) != 0)
        {
            pEm->Routine_2 = SPL_SCE_END;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_2 = SPL_SCE_PLAY;
            }
            pEm->Cdir_y += pEm->Sce_free1;
            Add_speedXYZ(pEm, 0, 0);
        }
        else
        {
            Add_speedXYZ(pEm, 0, 0);
            if ((pEm->Sce_flg & SCE_FLG_DOUBLE_SPEED) != 0)
            {
                if (JointMove(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE, 0x200) != 0)
                {
                    pEm->Routine_2 = SPL_SCE_END;
                    if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
                    {
                        pEm->Routine_2 = SPL_SCE_PLAY;
                    }
                    pEm->Cdir_y += pEm->Sce_free1;
                }
                Add_speedXYZ(pEm, 0, 0);
            }
            pEm->Cdir_y += pEm->Sce_free0;
        }
        break;
    case SPL_SCE_END:
        break;
    }
}
