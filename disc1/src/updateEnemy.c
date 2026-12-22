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

s32 Rnd();                                /* extern */
M2C_UNK espCall(s32, s16, M2C_UNK *, s16 *);  /* extern */
s32 updateMotionSequence(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK CompM(M2C_UNK *, s32, M2C_UNK *);   /* extern */
M2C_UNK padVibSet0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK padVibSet1(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK Pl_water(void *);                      /* extern */
u32 *checkEnemyWeaponHit(s32 *, s16, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK scaCheckFloor(s32 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK stageSoundEffect(M2C_UNK, void *);             /* extern */
M2C_UNK ApplyMatrixSV(M2C_UNK *, s16 *, s16 *);     /* extern */
M2C_UNK RotMatrix(void *, M2C_UNK *);           /* extern */
extern _B10 aimMotionTbl;
extern _B8 D_8001101C;
extern M2C_UNK Pl_weapon_kyan;
extern M2C_UNK pl_mv05_t2_init;
extern M2C_UNK pl_mv05_t2_spr;
extern s32 gScaCollisionFlags;

/**
 * Per-frame enemy update: advances the motion sequence, rebuilds the world matrix from the model's
 * joint matrices, tests the attack frames against the player, and plays the matching sounds and hit
 * effects. Finally it dispatches the current action's update handler, and it switches the enemy into
 * its finished mode when the motion ends or an attack hits the floor.
 */
void updateEnemy(void *pEnemy, M2C_UNK motionCtx, M2C_UNK pMotionSeq, s32 flags) {
    s16 seqOffsetTbl[6];
    s32 worldMat[8];
    s16 offsetVec[4];
    s32 hitBox[2];
    M2C_UNK attackFlags;
    s16 tmpS16;
    s32 tmpFlags;
    u32 *pHit;
    u8 frameTmp;
    void *pWork;
    s32 pSkel;
    
    *(_B10 *)&seqOffsetTbl[0] = aimMotionTbl;
    *(_B8 *)&hitBox[0] = D_8001101C;
    if (M2C_FIELD(pEnemy, u8 *, 7) == 0) {
        M2C_FIELD(pEnemy, u8 *, 7) = 1U;
        M2C_FIELD(pEnemy, s32 *, 0x14C) = (s32) ((&seqOffsetTbl[0])[(u16) M2C_FIELD(pEnemy, u16 *, 0x154) >> 0xD] + 0x70000);
        ((void (*)()) *((M2C_UNK *)((s8 *)&pl_mv05_t2_init + ((M2C_FIELD(pEnemy, u16 *, 0x10E) & 0xFFF) * 4))))(pEnemy);
        M2C_FIELD(pEnemy, s8 *, 0x16B) = 0;
        M2C_FIELD(pEnemy, s8 *, 0x16A) = 0;
        M2C_FIELD(pEnemy, s16 *, 0x15A) = 0;
        tmpFlags = M2C_FIELD(pEnemy, s32 *, 0) & 0x1FFFFFFF;
        M2C_FIELD(pEnemy, s32 *, 0) = tmpFlags;
        M2C_FIELD(pEnemy, s32 *, 0) = (s32) (tmpFlags | ((M2C_FIELD(pEnemy, u16 *, 0x154) & 0xE000) << 0x10));
    }
    if (!(flags & 0x100)) {
        s32 hitIdx = (M2C_FIELD(pEnemy, u16 *, 0x10E) & 0xFFF) - 1;
        if (((u32) (*((u8 *)((s8 *)&Pl_weapon_kyan + (hitIdx * 3))) & 0x7F) < (u8) M2C_FIELD(pEnemy, u8 *, 0x14D))) {
            M2C_FIELD(pEnemy, s16 *, 6) = 1;
            return;
        }
    }
    if (updateMotionSequence(pEnemy, motionCtx, pMotionSeq, 0x200) != 0) {
        M2C_FIELD(pEnemy, s16 *, 6) = 1;
    }
    if (!(flags & 0x100)) {
        if ((u8) M2C_FIELD(pEnemy, u8 *, 0x14D) >= 0x15U) {
            M2C_FIELD(pEnemy, s16 *, 6) = 1;
            M2C_FIELD(pEnemy, s32 *, 0x144) = 0;
            M2C_FIELD(pEnemy, s16 *, 0x148) = 0;
            return;
        }
        goto block_11;
    }
block_11:
    pWork = M2C_FIELD(pEnemy, M2C_UNK **, 0x198);
    RotMatrix(pEnemy + 0x74, pEnemy + 0x24);
    offsetVec[0] = 0;
    tmpS16 = M2C_FIELD(pEnemy, u8 *, 0x14D);
    offsetVec[1] = 0;
    offsetVec[2] = 0x12C - ((tmpS16 - 5) * 0xF);
    ApplyMatrixSV(pEnemy + 0x24, offsetVec, offsetVec);
    CompM(pEnemy + 0x24, pWork + 0x18, worldMat);
    CompM(worldMat, pWork + 0x624, worldMat);
    CompM(worldMat, pWork + 0x6D0, worldMat);
    CompM(worldMat, pWork + 0x77C, worldMat);
    tmpS16 = M2C_FIELD(pEnemy, s16 *, 0x10C);
    if (tmpS16 != 0) {
        if (tmpS16 < M2C_FIELD(pEnemy, s16 *, 0x1C2)) {
            frameTmp = M2C_FIELD(pEnemy, u8 *, 0x14D);
            if ((frameTmp < 6U) && (frameTmp & 1)) {
                Pl_water(pEnemy);
            }
        }
        if (M2C_FIELD(pEnemy, s16 *, 0x10C) < worldMat[6]) {
            espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(pEnemy, s16 *, 0x76), worldMat, NULL);
            if (M2C_FIELD(pEnemy, s8 *, 0x16A) == 0) {
                M2C_FIELD(pEnemy, s8 *, 0x16A) = 1;
                stageSoundEffect(0x01070001, pEnemy + 0x38);
            }
        }
    }
    pHit = NULL;
    if ((u32) (M2C_FIELD(pEnemy, u8 *, 0x14D) - 7) < 5U) {
        worldMat[6] += 0xC8;
        attackFlags = 0x20001;
        if (M2C_FIELD(pEnemy, u16 *, 0x154) & 0x2000) {
            attackFlags = 0x60001;
        }
        pHit = checkEnemyWeaponHit(&worldMat[5], M2C_FIELD(pEnemy, s16 *, 0x76), hitBox, attackFlags);
        if (pHit != NULL) {
            M2C_FIELD(pEnemy, u32 **, 0x1D8) = pHit;
        }
        worldMat[6] -= 0xC8;
    }
    worldMat[5] += offsetVec[0];
    worldMat[7] += offsetVec[2];
    scaCheckFloor(&worldMat[5], 0xA, 0x2080, 0);
    if (((u32) (M2C_FIELD(pEnemy, u8 *, 0x14D) - 7) < 6U) && (gScaCollisionFlags != 0)) {
        M2C_FIELD(pEnemy, s16 *, 6) = 6;
        M2C_FIELD(pEnemy, s32 *, 0x14C) = 0x30010;
        updateMotionSequence(pEnemy, motionCtx, pMotionSeq, 0x400);
        stageSoundEffect(0x01000001, pEnemy + 0x38);
        padVibSet0(6, 0);
        padVibSet1(3, 0xC8, 0);
        return;
    }
    if ((pHit != NULL) && (pHit != (u32 *)0xFF)) {
        stageSoundEffect(0x01060001, pEnemy + 0x38);
        M2C_FIELD(pEnemy, s8 *, 0x16B) = 2;
        padVibSet1(8, 0xA0, 0);
    }
    if ((M2C_FIELD(pEnemy, s8 *, 0x16B) != 0) && !(*M2C_FIELD(pWork, s32 **, 0x9C) & 0x10000)) {
        pSkel = (s32) M2C_FIELD(pEnemy, M2C_UNK **, 0x198);
        offsetVec[0] = 0xC8;
        offsetVec[1] = 0xC8;
        offsetVec[2] = 0;
        espCall(((((u32) *M2C_FIELD(pEnemy, u32 **, 0x1D8) >> 0x13) & 0x18) << 0x10) | 0xF38, M2C_FIELD(pEnemy, s16 *, 0x76), (u8 *)pSkel + 0x7AC, offsetVec);
        M2C_FIELD(pEnemy, s8 *, 0x16B) = (s8) ((u8) M2C_FIELD(pEnemy, s8 *, 0x16B) - 1);
    }
    if ((M2C_FIELD(pEnemy, u8 *, 8) == 0xD) && !(M2C_FIELD(pEnemy, u8 *, 0x14D) & 7)) {
        pWork = M2C_FIELD(pEnemy, M2C_UNK **, 0x198);
        offsetVec[0] = 0x100 - (Rnd() * 2);
        offsetVec[1] = -0x2E8 - (Rnd() * 2);
        offsetVec[2] = 0x100 - (Rnd() * 2);
        { s32 t2 = (Rnd() * 2) - 0x900; espCall(0x01262000, (s16) ((u16) M2C_FIELD(pEnemy, s16 *, 0x76) - t2), pWork + 0x48, offsetVec); }
    }
    ((void (*)()) *((M2C_UNK *)((s8 *)&pl_mv05_t2_spr + ((M2C_FIELD(pEnemy, u16 *, 0x10E) & 0xFFF) * 4))))(pEnemy);
}
