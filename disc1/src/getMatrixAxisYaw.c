struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR D_80011154;
void transformVecByYawMatrix(s32 arg0, s32 arg1, struct SVECTOR *arg2, struct SVECTOR *arg3);

int abs(int);
/**
 * Rotates the fixed direction D_80011154 by the yaw matrix and buckets the result into a coarse axis
 * code: 0 when the X component is within 0x4000, 1 when it is not, and 2 when the Z component exceeds
 * 0x4000. The SCA rectangle collision routines use it to choose which axis to test.
 */
u32 getMatrixAxisYaw(s32 *pM) {
    struct SVECTOR rotatedDir;
    s32 absX;
    s32 absZ;
    u32 axisX;
    u32 axisZ;

    rotatedDir = D_80011154;
    transformVecByYawMatrix(0, (s32)pM, &rotatedDir, &rotatedDir);
    absZ = rotatedDir.vz;
    absX = (rotatedDir.vx < 0) ? -rotatedDir.vx : rotatedDir.vx;
    axisX = absX <= 0x4000;
    absZ = abs(absZ);
    axisX ^= 1;
    if (absZ <= 0x4000) {
        return axisX;
    }
    axisZ = 2;
    return axisZ;
}
