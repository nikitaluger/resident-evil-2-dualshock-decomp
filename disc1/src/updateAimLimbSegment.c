/* 32-byte GTE matrix: 3x3 rotation in the first 18 bytes, translation after. */
struct GteMatrix {
    s32 w[8];
};

/* Scratch area for the composed aim matrix. pre/post are never touched; they
 * only reproduce the original stack frame (matrix at $sp+0x58, frame 0xD0). */
struct AimLimbScratch {
    s32 pre[8];
    struct GteMatrix mat;
    s32 post[16];
};

/* Fields touched in one aim-limb part (PARTS_W, 0xAC bytes per part). */
struct AimLimbPart {
    u8 pad0[0x6A];
    u16 angleY;  /* +0x6A: limb yaw, read as an unsigned angle */
    u16 angleZ;  /* +0x6C: limb roll, masked to 12 bits */
};

/* Fields touched in the actor's ENEMY_WORK. */
struct AimLimbActor {
    u8 pad0[0x74];
    u16 dirX;            /* +0x74: direction X */
    u16 dirY;            /* +0x76: direction Y */
    u8 pad78[0x120];
    struct AimLimbPart *parts; /* +0x198: PARTS_W array */
};

void RotMatrix(void *arg0, void *arg1);
void CompM(s32 *arg0, s32 *arg1, s32 *arg2);
void updateAimLimbTransform(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);

/**
 * Re-aims one limb segment of an actor. Rotates the actor's base matrix by the
 * direction angles at +0x74, composes it into part 0's matrix, wraps part 0's
 * roll to 12 bits, then feeds part 9 to updateAimLimbTransform with this
 * segment's tuning constants and the yaw shared by the actor and part 0.
 */
void updateAimLimbSegment(struct AimLimbActor *arg0) {
    struct AimLimbPart *basePart;
    struct AimLimbPart *aimPart;
    void *baseMat;
    s32 *pMat;
    s16 aimYaw;
    struct AimLimbScratch loc;

    aimPart = arg0->parts;
    baseMat = (char *) arg0 + 0x24;
    RotMatrix((char *) arg0 + 0x74, baseMat);
    pMat = loc.mat.w;
    basePart = aimPart;
    aimPart = (struct AimLimbPart *) ((char *) aimPart + 0x60C);
    CompM(baseMat, (s32 *) ((char *) basePart + 0x18), pMat);
    aimYaw = arg0->dirY + basePart->angleY;
    basePart->angleZ &= 0xFFF;
    updateAimLimbTransform(aimPart, pMat, 0x190, 0, 0x28, 4, 0, 0x190, 0, 0x18, 4, 0, aimYaw);
}
