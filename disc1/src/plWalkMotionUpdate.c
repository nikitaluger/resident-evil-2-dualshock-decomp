s32 Rnd(void);
u32 updateMotionSequence(u8 *, u32, u32, u32);
s32 espCall(s32, s16, void *, s16 *);
s32 playFootstepSE(s32, s32, void *);
extern s32 gGameStatusFlags[];
extern u8 walk_mot;

/* Copy of the walk speed table: 3 s16 entries {0, 3, 6}. */
typedef struct {
    s16 v[3];
} WalkMotTable;

/* Fields of the enemy/player work struct this walk sub-routine touches,
 * with the shared ENEMY_WORK layout. */
typedef struct {
    u8 pad00[6];
    u8 Routine_2;         /* 0x006: sub-routine state */
    u8 pad07[0x6F];
    s16 Cdir_y;           /* 0x076: facing direction */
    u8 pad78[0x94];
    s16 Water;            /* 0x10C: water surface height under the actor */
    u8 pad10E[0x36];
    s32 Spd_x;            /* 0x144: movement speed X (the store also covers Spd_y) */
    s16 Spd_z;            /* 0x148: movement speed Z */
    u8 pad14A[2];
    u8 Move_no;           /* 0x14C: motion number */
    u8 Move_cnt;          /* 0x14D: frame within the motion */
    u8 Hokan_flg;         /* 0x14E: interpolation frames */
    u8 Mplay_flg;         /* 0x14F */
    u8 pad150;
    s8 D_life_u;          /* 0x151: walk speed table index */
    u8 pad152[0x26];
    s32 *pNow_seq;        /* 0x178: current sequence frame word */
    u8 pad17C[4];
    u32 pSub0_kan_t_ptr;  /* 0x180: sub-motion 0 Kan table */
    u32 pSub0_seq_t_ptr;  /* 0x184: sub-motion 0 Seq table */
    u8 pad188[0x10];
    void *pSin_parts_ptr; /* 0x198: body-part work array (feet are parts 0xB and 0xE) */
} PlWalkWork;

/**
 * Per-frame update of the player's walk sub-routine (Routine_2 state 0 or 1).
 * On the first call it picks the walk speed from walk_mot[D_life_u], packs it
 * into the motion word with interpolation 7, clears the X/Z speeds and the
 * busy/hold status flags. Every frame it advances the joint motion sequence,
 * plays the footstep sound (and sets a room flag) when the sequence step bit is
 * set, and spawns a dust/water effect at each foot while the foot is close to
 * the water surface.
 */
void plWalkMotionUpdate(PlWalkWork *pEm) {
    WalkMotTable walkMot;
    s16 espPos[3];
    s32 moveFlags;
    void *pParts;
    void *pParts2;

    walkMot = *(WalkMotTable *)&walk_mot;
    switch (pEm->Routine_2) {
    case 0:
        *(u32 *)&pEm->Move_no = walkMot.v[pEm->D_life_u] + 0x70000;
        pEm->Routine_2 = 1;
        pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        gGameStatusFlags[0] &= ~0x80;
        gGameStatusFlags[0] &= ~0x40;
        /* fallthrough */
    case 1:
        updateMotionSequence((u8 *)pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        moveFlags = *pEm->pNow_seq;
        if (moveFlags & 0x4000) {
            playFootstepSE(0, (((u32)(moveFlags & 0x2000) >> 0xD) * 3) + 4, pEm);
            *Room_player_flg |= 2;
        }
        if ((pEm->Water != 0) && (pEm->Move_cnt & 1)) {
            pParts = pEm->pSin_parts_ptr;
            espPos[0] = 0;
            espPos[1] = 0x12C;
            espPos[2] = 0;
            if (pEm->Water < *(s32 *)((u8 *)pParts + 0x7C4) + 0x12C) {
                espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, pEm->Cdir_y, (void *)((u8 *)pParts + 0x7AC), espPos);
            }
            pParts2 = pEm->pSin_parts_ptr;
            if (pEm->Water < *(s32 *)((u8 *)pParts2 + 0x9C8) + 0x12C) {
                espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, pEm->Cdir_y, (void *)((u8 *)pParts2 + 0x9B0), espPos);
            }
        }
        break;
    }
}
