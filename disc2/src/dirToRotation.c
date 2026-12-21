/* identical to func_80046F98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
s16 ratan2Fixed(s32 arg0, s32 arg1);
u32 isqrt(s32 arg0);

/**
 * Converts a direction vector into PSX rotation angles (yaw and pitch), storing the result in rot. The
 * roll component is set to zero.
 */
void dirToRotation(struct SVECTOR *dir, struct SVECTOR *rot) {
    s16 yaw;
    s16 pitch;
    s32 horizLen;

    yaw = ratan2Fixed(dir->vx, dir->vz);
    horizLen = isqrt(dir->vx * dir->vx + dir->vz * dir->vz);
    pitch = ratan2Fixed(horizLen, -dir->vy);
    rot->vx = 0;
    rot->vy = yaw;
    rot->vz = (pitch - 0x400) & 0xFFF;
}
