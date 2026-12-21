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
void ComposeMatrix(s32 *arg0, s32 *arg1, s32 *arg2);
void UpdateAimJointAngles(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);

/**
 * Builds an aim-joint matrix for an actor part: rotates from local angles,
 * composes the part matrix, wraps the part angle, and updates aim joint angles
 * with the combined aim angle.
 */
void updateAimJointTransform(struct Arg *arg) {
    struct Other *part;
    struct Other *base;
    s32 *outMat;
    s16 aimSum;
    struct Local loc;

    part = arg->ptr198;
    base = part;
    part = (struct Other *) ((char *) part + 0xA14);
    if (!(arg->word0 & 0x40000)) {
        RotMatrix((char *) arg + 0x74, (char *) arg + 0x24);
    }
    outMat = (s32 *) ((char *) base + 0x48);
    ComposeMatrix((s32 *) ((char *) arg + 0x24), (s32 *) ((char *) base + 0x18), outMat);
    aimSum = arg->f74[1] + base->f6A;
    base->f6C &= 0xFFF;
    UpdateAimJointAngles(part, outMat, 0x190, 0x64, 0x30, 4, 0, 0x32, 0, 0x30, 6, 0, aimSum);
}
