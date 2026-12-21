struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR gFrontSvec;
void Rot_vector(s16 arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

/**
 * Computes and stores an entity's front position: Fpos_x/Fpos_z (+0x15C/+0x160) are its world position
 * (+0x38/+0x40) plus an offset rotated into the facing direction (+0x76). The offset length comes from
 * the halfword at +0x90 scaled by 179/128 and rotated through the shared gFrontSvec scratch vector.
 */
void Set_front_pos(u8 *pEm) {
    register struct SVECTOR *pVec;
    s32 frontOfs;

    pVec = &gFrontSvec;
    frontOfs = (s32)((u32)*(u16 *)(pEm + 0x90) * 0xB3) >> 7;
    gFrontSvec.vz = 0;
    pVec->vx = frontOfs;
    Rot_vector(*(s16 *)(pEm + 0x76), pVec, pVec);
    *(s16 *)(pEm + 0x15C) = pVec->vx + *(s32 *)(pEm + 0x38);
    *(s16 *)(pEm + 0x160) = gFrontSvec.vz + *(s32 *)(pEm + 0x40);
}
