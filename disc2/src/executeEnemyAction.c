/* identical to func_80042C64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot  */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

typedef struct { s16 h[5]; } _B10;
typedef struct { u8 b[8]; } _B8;

s32 randByte();                                /* extern */
M2C_UNK espCall(s32, s16, M2C_UNK *, s16 *);  /* extern */
s32 advanceAnimationFrame(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK ComposeMatrix(M2C_UNK *, s32, M2C_UNK *);   /* extern */
M2C_UNK padVibSet0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK padVibSet1(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK spawnActorParticleBurst(void *);                      /* extern */
u32 *CheckEnemyWeaponHit(s32 *, s16, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK scaCheckCollision(s32 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK soundEffect(M2C_UNK, void *);             /* extern */
M2C_UNK ApplyMatrix(M2C_UNK *, s16 *, s16 *);     /* extern */
M2C_UNK RotMatrix(void *, M2C_UNK *);           /* extern */
extern _B10 D_80011010;
extern _B8 D_8001101C;
extern M2C_UNK gPlWeaponAimParamTbl;
extern M2C_UNK gItemIdActionRoutineTable;
extern M2C_UNK gItemIdAttackEffectRoutineTable;
extern s32 gScaCollisionFlg;

/**
 * Shared enemy action driver, reached through the per-type action tables. On the first call it
 * initializes the action (animation id from the type tables, per-type init handler, status flags);
 * afterwards it advances the animation, checks the hit reaction, updates the part matrices and spawns
 * the splash, blood and footstep effects, tests weapon hits and finally runs the per-type step
 * handler.
 */
void executeEnemyAction(void *pEm, M2C_UNK animSeq, M2C_UNK animData, s32 flags) {
    s16 sp10[6];
    s32 sp20[8];
    s16 sp40[4];
    s32 sp48[2];
    M2C_UNK hitFlags;
    s16 animFrame;
    s32 statusFlags;
    u32 *pWeaponHit;
    u8 animFrameU8;
    void *pParts2;
    s32 pParts;
    
    *(_B10 *)&sp10[0] = D_80011010;
    *(_B8 *)&sp48[0] = D_8001101C;
    if (M2C_FIELD(pEm, u8 *, 7) == 0) {
        M2C_FIELD(pEm, u8 *, 7) = 1U;
        M2C_FIELD(pEm, s32 *, 0x14C) = (s32) ((&sp10[0])[(u16) M2C_FIELD(pEm, u16 *, 0x154) >> 0xD] + 0x70000);
        ((void (*)()) *((M2C_UNK *)((s8 *)&gItemIdActionRoutineTable + ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) * 4))))(pEm);
        M2C_FIELD(pEm, s8 *, 0x16B) = 0;
        M2C_FIELD(pEm, s8 *, 0x16A) = 0;
        M2C_FIELD(pEm, s16 *, 0x15A) = 0;
        statusFlags = M2C_FIELD(pEm, s32 *, 0) & 0x1FFFFFFF;
        M2C_FIELD(pEm, s32 *, 0) = statusFlags;
        M2C_FIELD(pEm, s32 *, 0) = (s32) (statusFlags | ((M2C_FIELD(pEm, u16 *, 0x154) & 0xE000) << 0x10));
    }
    if (!(flags & 0x100)) {
        s32 hitIdx = (M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) - 1;
        if (((u32) (*((u8 *)((s8 *)&gPlWeaponAimParamTbl + (hitIdx * 3))) & 0x7F) < (u8) M2C_FIELD(pEm, u8 *, 0x14D))) {
            M2C_FIELD(pEm, s16 *, 6) = 1;
            return;
        }
    }
    if (advanceAnimationFrame(pEm, animSeq, animData, 0x200) != 0) {
        M2C_FIELD(pEm, s16 *, 6) = 1;
    }
    if (!(flags & 0x100)) {
        if ((u8) M2C_FIELD(pEm, u8 *, 0x14D) >= 0x15U) {
            M2C_FIELD(pEm, s16 *, 6) = 1;
            M2C_FIELD(pEm, s32 *, 0x144) = 0;
            M2C_FIELD(pEm, s16 *, 0x148) = 0;
            return;
        }
        goto block_11;
    }
block_11:
    pParts2 = M2C_FIELD(pEm, M2C_UNK **, 0x198);
    RotMatrix(pEm + 0x74, pEm + 0x24);
    sp40[0] = 0;
    animFrame = M2C_FIELD(pEm, u8 *, 0x14D);
    sp40[1] = 0;
    sp40[2] = 0x12C - ((animFrame - 5) * 0xF);
    ApplyMatrix(pEm + 0x24, sp40, sp40);
    ComposeMatrix(pEm + 0x24, pParts2 + 0x18, sp20);
    ComposeMatrix(sp20, pParts2 + 0x624, sp20);
    ComposeMatrix(sp20, pParts2 + 0x6D0, sp20);
    ComposeMatrix(sp20, pParts2 + 0x77C, sp20);
    animFrame = M2C_FIELD(pEm, s16 *, 0x10C);
    if (animFrame != 0) {
        if (animFrame < M2C_FIELD(pEm, s16 *, 0x1C2)) {
            animFrameU8 = M2C_FIELD(pEm, u8 *, 0x14D);
            if ((animFrameU8 < 6U) && (animFrameU8 & 1)) {
                spawnActorParticleBurst(pEm);
            }
        }
        if (M2C_FIELD(pEm, s16 *, 0x10C) < sp20[6]) {
            espCall(((randByte() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(pEm, s16 *, 0x76), sp20, NULL);
            if (M2C_FIELD(pEm, s8 *, 0x16A) == 0) {
                M2C_FIELD(pEm, s8 *, 0x16A) = 1;
                soundEffect(0x01070001, pEm + 0x38);
            }
        }
    }
    pWeaponHit = NULL;
    if ((u32) (M2C_FIELD(pEm, u8 *, 0x14D) - 7) < 5U) {
        sp20[6] += 0xC8;
        hitFlags = 0x20001;
        if (M2C_FIELD(pEm, u16 *, 0x154) & 0x2000) {
            hitFlags = 0x60001;
        }
        pWeaponHit = CheckEnemyWeaponHit(&sp20[5], M2C_FIELD(pEm, s16 *, 0x76), sp48, hitFlags);
        if (pWeaponHit != NULL) {
            M2C_FIELD(pEm, u32 **, 0x1D8) = pWeaponHit;
        }
        sp20[6] -= 0xC8;
    }
    sp20[5] += sp40[0];
    sp20[7] += sp40[2];
    scaCheckCollision(&sp20[5], 0xA, 0x2080, 0);
    if (((u32) (M2C_FIELD(pEm, u8 *, 0x14D) - 7) < 6U) && (gScaCollisionFlg != 0)) {
        M2C_FIELD(pEm, s16 *, 6) = 6;
        M2C_FIELD(pEm, s32 *, 0x14C) = 0x30010;
        advanceAnimationFrame(pEm, animSeq, animData, 0x400);
        soundEffect(0x01000001, pEm + 0x38);
        padVibSet0(6, 0);
        padVibSet1(3, 0xC8, 0);
        return;
    }
    if ((pWeaponHit != NULL) && (pWeaponHit != (u32 *)0xFF)) {
        soundEffect(0x01060001, pEm + 0x38);
        M2C_FIELD(pEm, s8 *, 0x16B) = 2;
        padVibSet1(8, 0xA0, 0);
    }
    if ((M2C_FIELD(pEm, s8 *, 0x16B) != 0) && !(*M2C_FIELD(pParts2, s32 **, 0x9C) & 0x10000)) {
        pParts = (s32) M2C_FIELD(pEm, M2C_UNK **, 0x198);
        sp40[0] = 0xC8;
        sp40[1] = 0xC8;
        sp40[2] = 0;
        espCall(((((u32) *M2C_FIELD(pEm, u32 **, 0x1D8) >> 0x13) & 0x18) << 0x10) | 0xF38, M2C_FIELD(pEm, s16 *, 0x76), (u8 *)pParts + 0x7AC, sp40);
        M2C_FIELD(pEm, s8 *, 0x16B) = (s8) ((u8) M2C_FIELD(pEm, s8 *, 0x16B) - 1);
    }
    if ((M2C_FIELD(pEm, u8 *, 8) == 0xD) && !(M2C_FIELD(pEm, u8 *, 0x14D) & 7)) {
        pParts2 = M2C_FIELD(pEm, M2C_UNK **, 0x198);
        sp40[0] = 0x100 - (randByte() * 2);
        sp40[1] = -0x2E8 - (randByte() * 2);
        sp40[2] = 0x100 - (randByte() * 2);
        { s32 t2 = (randByte() * 2) - 0x900; espCall(0x01262000, (s16) ((u16) M2C_FIELD(pEm, s16 *, 0x76) - t2), pParts2 + 0x48, sp40); }
    }
    ((void (*)()) *((M2C_UNK *)((s8 *)&gItemIdAttackEffectRoutineTable + ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) * 4))))(pEm);
}
