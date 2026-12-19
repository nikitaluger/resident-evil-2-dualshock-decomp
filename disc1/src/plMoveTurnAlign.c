s32 playFootstepSE(s32 arg0, s32 arg1, void *arg2);
void stageSoundEffect(s32 arg0, void *arg1);
u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void moveByFacingXZ(void *arg0, s32 arg1);
void footSetPlayer(u8 *arg0, u32 arg1, u32 arg2);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);
void padVibFadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern u8 walk_mot;

typedef struct {
    s16 v[3];
} WalkMotTable;

typedef struct {
    u8 pad00[4];
    s32 Routine_0;
    u8 Id;
    u8 pad09[0x6D];
    u16 Cdir_y;
    u8 pad78[0xCC];
    s16 Spd_x;
    u8 pad146[2];
    s16 Spd_z;
    u8 pad14A[2];
    s32 Move_no;
    u8 pad150;
    s8 D_life_u;
    u8 pad152[0x26];
    s32 *pNow_seq;
    u8 pad17C[4];
    u32 pSub0_kan_t_ptr;
    u32 pSub0_seq_t_ptr;
} PlMvWork;

/**
 * Player movement routine 0x0A: aligns the player's facing direction, then plays a step motion with footstep sound, pad vibration, and foot placement.
 */
void plMoveTurnAlign(PlMvWork *pEm, u32 pKan_t_ptr, u32 pSeq_t_ptr) {
    WalkMotTable walkMot;
    s32 nowSeq;

    walkMot = *(WalkMotTable *)&walk_mot;
    switch (((u8 *)pEm)[6]) {
    case 0:
        ((u8 *)pEm)[6] = 1;
        pEm->Move_no = walkMot.v[pEm->D_life_u] + 0x70000;
        /* fallthrough */
    case 1:
        nowSeq = *pEm->pNow_seq;
        if (nowSeq & 0x4000) {
            playFootstepSE(1, (((u32)(nowSeq & 0x2000) >> 0xD) * 3) + 4, pEm);
            *Room_player_flg |= 4;
        }
        updateMotionSequence((u8 *)pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        if (pEm->Cdir_y & 0x200) {
            pEm->Cdir_y += (pEm->Cdir_y >> 2) & 0xFF;
        } else {
            pEm->Cdir_y -= (pEm->Cdir_y >> 2) & 0xFF;
        }
        if ((pEm->Cdir_y & 0x3E0) == 0) {
            pEm->Cdir_y &= 0xFF00;
            ((u8 *)pEm)[6] = 2;
        }
        break;
    case 2:
        ((u8 *)pEm)[6] = 3;
        pEm->Move_no = 0x70007;
        /* fallthrough */
    case 3:
        ((u8 *)pEm)[6] += updateMotionSequence((u8 *)pEm, pKan_t_ptr, pSeq_t_ptr, 0x200);
        break;
    case 4:
        ((u8 *)pEm)[6] = 5;
        pEm->Move_no = 0x70008;
        /* fallthrough */
    case 5:
        if (((u8 *)pEm)[0x14D] == 1) {
            stageSoundEffect(0x2040001, (u8 *)pEm + 0x38);
            padVibSet0(2, 0);
            padVibSet1(3, 0x96, 0);
            padVibFadeSet(0x14, 0x96, 0, 3);
        }
        updateMotionSequence((u8 *)pEm, pKan_t_ptr, pSeq_t_ptr, 0x200);
        if (pEm->Id == 15) {
            pEm->Spd_x = 5;
        }
        if (*pEm->pNow_seq & 0x2000) {
            if (pEm->Id != 15) {
                footSetPlayer((u8 *)pEm, 1, 0);
            } else {
                footSetPlayer((u8 *)pEm, 1, 1);
            }
        }
        pEm->Spd_z = 0;
        moveByFacingXZ(pEm, 0);
        break;
    case 6:
        ((u8 *)pEm)[6] += updateMotionSequence((u8 *)pEm, pKan_t_ptr, pSeq_t_ptr, 0x10200);
        break;
    case 7:
        pEm->Routine_0 = 1;
        break;
    }
}
