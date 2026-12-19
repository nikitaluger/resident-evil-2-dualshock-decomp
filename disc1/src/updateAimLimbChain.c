typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

struct Mat8 {
    s32 w[8];
};

struct AimLimbScratch {
    s32 pre[8];
    struct Mat8 mat;
    s32 post[16];
};

void RotMatrix(void *arg0, void *arg1);
void CompM(s32 *arg0, s32 *arg1, s32 *arg2);
void updateAimLimbTransform(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);

/** Rebuilds the aim matrices of an entity and updates its four-segment aim limb
 *  chain. The entity's parts work (at +0x198) supplies the rotation matrix, the
 *  parent parts block and the limb work array; the shared yaw is either the sum
 *  of the part angles or that sum plus the parent's angle, depending on a flag
 *  bit. Each segment is then re-aimed with its own length/width constants. */
void updateAimLimbChain(void *arg0) {
    struct AimLimbScratch local;
    void *partsBase;
    void *parentParts;
    void *parts;
    s32 *mat;
    s32 *aimMatrix;
    s16 angleSum;
    s16 baseYaw;

    parts = *(void **)((u8 *)arg0 + 0x198);
    partsBase = parts;
    parentParts = (u8 *)parts + 0x560;
    parts = (u8 *)parts + 0xA14;
    if (!(*(s32 *)arg0 & 0x40000)) {
        RotMatrix((u8 *)arg0 + 0x74, (u8 *)arg0 + 0x24);
    }
    mat = local.mat.w;
    CompM((s32 *)((u8 *)arg0 + 0x24), (s32 *)((u8 *)partsBase + 0x18), mat);
    aimMatrix = (s32 *)((u8 *)parentParts + 0x48);
    CompM(mat, (s32 *)((u8 *)parentParts + 0x18), aimMatrix);
    angleSum = *(u16 *)((u8 *)parentParts + 0x6A) + (*(u16 *)((u8 *)arg0 + 0x76) + *(u16 *)((u8 *)partsBase + 0x6A));
    *(u16 *)((u8 *)partsBase + 0x6C) &= 0xFFF;
    if (*(u8 *)((u8 *)arg0 + 0x1C0) & 1) {
        baseYaw = angleSum;
    } else {
        baseYaw = *(u16 *)((u8 *)parentParts + 0x98) + angleSum;
    }
    updateAimLimbTransform(parts, aimMatrix, 0x190, 0x64, 0x28, 2, 0, 0x190, 0x64, 0x18, 4, 0, (s32)baseYaw);
    updateAimLimbTransform((u8 *)parts + 0xAC, (s32 *)((u8 *)parts + 0x48), 0x15E, 0, 0x30, 4, 0x96, 0x96, 0, 0x18, 6, 0, (s32)baseYaw);
    updateAimLimbTransform((u8 *)parts + 0x158, (s32 *)((u8 *)parts + 0xF4), 0x12C, 0, 0x30, 4, 0, 0x96, 0, 0x18, 6, 0, (s32)baseYaw);
    updateAimLimbTransform((u8 *)parts + 0x204, (s32 *)((u8 *)parts + 0x1A0), 0xFA, 0, 0x30, 4, 0, 0x64, 0, 0x18, 6, 0, (s32)baseYaw);
}
