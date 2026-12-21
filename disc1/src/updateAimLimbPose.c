struct Mat8 {
    s32 w[8];
};

struct Local {
    s32 pre[8];
    struct Mat8 mat;
    s32 post[16];
};

struct Other {
    u8 pad0[0x6A];
    u16 f6A;
    u16 f6C;
};

struct Arg {
    s32 word0;
    u8 pad4[0x70];
    u16 f74[2];
    u8 pad78[0x120];
    struct Other *ptr198;
};

void RotMatrix(void *arg0, void *arg1);
void CompM(s32 *arg0, s32 *arg1, s32 *arg2);
void updateAimLimbTransform(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);

/**
 * Builds the actor's aim transform and updates the aiming limb pose.
 *
 * Rotates the base matrix when needed, composes it with the actor's part matrix,
 * then applies the aim-limb transform with fixed tuning parameters.
 */
void updateAimLimbPose(struct Arg *arg0) {
    struct Other *parts;
    struct Other *basePart;
    s32 *partMat;
    s16 aimYaw;
    struct Local loc;

    parts = arg0->ptr198;
    basePart = parts;
    parts = (struct Other *) ((char *) parts + 0xA14);
    if (!(arg0->word0 & 0x40000)) {
        RotMatrix((char *) arg0 + 0x74, (char *) arg0 + 0x24);
    }
    partMat = (s32 *) ((char *) basePart + 0x48);
    CompM((s32 *) ((char *) arg0 + 0x24), (s32 *) ((char *) basePart + 0x18), partMat);
    aimYaw = arg0->f74[1] + basePart->f6A;
    basePart->f6C &= 0xFFF;
    updateAimLimbTransform(parts, partMat, 0x190, 0x64, 0x30, 4, 0, 0x32, 0, 0x30, 6, 0, aimYaw);
}
