/* identical to updateAimPose in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

struct Mat8 {
    s32 w[8];
};

struct Local {
    s32 pre[8];
    struct Mat8 mat;
    s32 post[16];
};

void RotMatrix(void *arg0, void *arg1);
void ComposeMatrix(s32 *arg0, s32 *arg1, s32 *arg2);
void UpdateAimJointAngles(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);

/**
 * Composes the entity's body and shoulder matrices, derives the summed aim angle, then drives the
 * four-joint aim chain (each joint given its rotation limits and index) so the character's upper body
 * points where it is aiming. The rotation matrix is only rebuilt when the entity's cached-matrix flag
 * is clear.
 */
void updateAimPose(void *arg0) {
    struct Local scratch;
    void *body;
    void *shoulder;
    void *jointBase;
    s32 *composedMat;
    s32 *jointMat;
    s16 angleSum;
    s16 aimAngle;

    jointBase = *(void **)((u8 *)arg0 + 0x198);
    body = jointBase;
    shoulder = (u8 *)jointBase + 0x560;
    jointBase = (u8 *)jointBase + 0xA14;
    if (!(*(s32 *)arg0 & 0x40000)) {
        RotMatrix((u8 *)arg0 + 0x74, (u8 *)arg0 + 0x24);
    }
    composedMat = scratch.mat.w;
    ComposeMatrix((s32 *)((u8 *)arg0 + 0x24), (s32 *)((u8 *)body + 0x18), composedMat);
    jointMat = (s32 *)((u8 *)shoulder + 0x48);
    ComposeMatrix(composedMat, (s32 *)((u8 *)shoulder + 0x18), jointMat);
    angleSum = *(u16 *)((u8 *)shoulder + 0x6A) + (*(u16 *)((u8 *)arg0 + 0x76) + *(u16 *)((u8 *)body + 0x6A));
    *(u16 *)((u8 *)body + 0x6C) &= 0xFFF;
    if (*(u8 *)((u8 *)arg0 + 0x1C0) & 1) {
        aimAngle = angleSum;
    } else {
        aimAngle = *(u16 *)((u8 *)shoulder + 0x98) + angleSum;
    }
    UpdateAimJointAngles(jointBase, jointMat, 0x190, 0x64, 0x28, 2, 0, 0x190, 0x64, 0x18, 4, 0, (s32)aimAngle);
    UpdateAimJointAngles((u8 *)jointBase + 0xAC, (s32 *)((u8 *)jointBase + 0x48), 0x15E, 0, 0x30, 4, 0x96, 0x96, 0, 0x18, 6, 0, (s32)aimAngle);
    UpdateAimJointAngles((u8 *)jointBase + 0x158, (s32 *)((u8 *)jointBase + 0xF4), 0x12C, 0, 0x30, 4, 0, 0x96, 0, 0x18, 6, 0, (s32)aimAngle);
    UpdateAimJointAngles((u8 *)jointBase + 0x204, (s32 *)((u8 *)jointBase + 0x1A0), 0xFA, 0, 0x30, 4, 0, 0x64, 0, 0x18, 6, 0, (s32)aimAngle);
}
