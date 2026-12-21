struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
s16 atan2Fixed(s32 arg0, s32 arg1);
u32 SquareRoot0(s32 arg0);

/**
 * Computes the yaw and pitch of a direction vector as 12-bit angles: vy gets atan2(vx, vz), vz gets
 * the elevation angle from the XZ length and -vy minus 90 degrees, and vx is cleared.
 */
void calcVectorRotation(struct SVECTOR *pVec, struct SVECTOR *pRot) {
    s16 yaw;
    s16 pitch;
    s32 lenXZ;

    yaw = atan2Fixed(pVec->vx, pVec->vz);
    lenXZ = SquareRoot0(pVec->vx * pVec->vx + pVec->vz * pVec->vz);
    pitch = atan2Fixed(lenXZ, -pVec->vy);
    pRot->vx = 0;
    pRot->vy = yaw;
    pRot->vz = (pitch - 0x400) & 0xFFF;
}
