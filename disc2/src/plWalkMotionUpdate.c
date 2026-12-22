/**
 * Per-frame walk-motion update for the player character, called from the
 * player action table.  The first call selects the walk speed from
 * gWalkSpeedTable (indexed by the gait index), starts the walk animation and
 * clears two status flags; every call then advances the animation frame,
 * plays a footstep sound when the animation frame asks for it, and spawns
 * foot-dust ESP particles at the two leg parts while the player is low enough.
 */
extern u16 gActorClimbFlag[];
s32 randByte(void);
u32 advanceAnimationFrame(u8 *, u32, u32, u32);
s32 espCall(s32, s16, void *, s16 *);
s32 playFootstepSound(s32, s32, void *);
extern s32 gGameStatusFlag[];
extern u8 gWalkSpeedTable;

typedef struct {
    s16 v[3];
} WalkSpeed;

/* Partial view of the player work: only the fields the walk code touches. */
typedef struct PlWalkWork {
    u8 pad_00[6];
    u8 walkState;       /* 0x06: 0 = start walk, 1 = walking */
    u8 pad_07[0x6F];
    s16 facing;         /* 0x76: body facing angle */
    u8 pad_78[0x94];
    s16 posY;           /* 0x10C: height compared with the ground level */
    u8 pad_10E[0x36];
    s32 unk_144;        /* 0x144 */
    s16 unk_148;        /* 0x148 */
    u8 pad_14A[2];
    s32 animParam;      /* 0x14C: animation offset; low byte indexes the sequence */
    u8 pad_150;
    s8 speedIndex;      /* 0x151: index into gWalkSpeedTable */
    u8 pad_152[0x26];
    s32 *pFrameData;    /* 0x178: current animation frame data */
    u8 pad_17C[4];
    u32 pKanData;       /* 0x180: animation data for advanceAnimationFrame */
    u32 pSeqData;       /* 0x184: animation sequence for advanceAnimationFrame */
    u8 pad_188[0x10];
    void *pParts;       /* 0x198: parts array base */
} PlWalkWork;

void plWalkMotionUpdate(PlWalkWork *pPlayer) {
    WalkSpeed walkSpeed;
    s16 espPos[3];
    s32 frameFlags;
    void *pParts;
    void *pParts2;

    walkSpeed = *(WalkSpeed *)&gWalkSpeedTable;
    switch (pPlayer->walkState) {
    case 0:
        pPlayer->animParam = walkSpeed.v[pPlayer->speedIndex] + 0x70000;
        pPlayer->walkState = 1;
        pPlayer->unk_144 = 0;
        pPlayer->unk_148 = 0;
        gGameStatusFlag[0] &= ~0x80;
        gGameStatusFlag[0] &= ~0x40;
        /* fallthrough */
    case 1:
        advanceAnimationFrame((u8 *)pPlayer, pPlayer->pKanData, pPlayer->pSeqData, 0x200);
        frameFlags = *pPlayer->pFrameData;
        if (frameFlags & 0x4000) {
            playFootstepSound(0, (((u32)(frameFlags & 0x2000) >> 0xD) * 3) + 4, pPlayer);
            *gActorClimbFlag |= 2;
        }
        if ((pPlayer->posY != 0) && (((u8 *)&pPlayer->animParam)[1] & 1)) {
            pParts = pPlayer->pParts;
            espPos[0] = 0;
            espPos[1] = 0x12C;
            espPos[2] = 0;
            if (pPlayer->posY < *(s32 *)((u8 *)pParts + 0x7C4) + 0x12C) {
                espCall(((randByte() * 4) + 0x60C) | 0x1A000000, pPlayer->facing, (void *)((u8 *)pParts + 0x7AC), espPos);
            }
            pParts2 = pPlayer->pParts;
            if (pPlayer->posY < *(s32 *)((u8 *)pParts2 + 0x9C8) + 0x12C) {
                espCall(((randByte() * 4) + 0x60C) | 0x1A000000, pPlayer->facing, (void *)((u8 *)pParts2 + 0x9B0), espPos);
            }
        }
        break;
    }
}
