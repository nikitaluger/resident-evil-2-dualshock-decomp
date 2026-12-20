typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    int Pos_y;
    int Pos_z;
    unsigned char pad2[0x32];
    short Cdir_y;
    unsigned char pad3[0xC];
    int AtX;
    int AtY;
    int AtZ;
    unsigned short AtW;
    unsigned short AtD;
    unsigned short Ofs_x;
    unsigned short Ofs_z;
    short Ofs_y;
    unsigned short At_w;
    unsigned short At_d;
    unsigned short At_h;
    short Atw_x;
    short Atw_z;
} WORK;

void Rot_vector(short, SVECTOR *, SVECTOR *);
int abs(int);

/**
 * Tests whether the other actor lies inside this actor's attack box. It builds the attack origin from
 * the actor's facing and width, rejects targets outside the box extents, then re-checks along the axis
 * with the larger separation; returns 1 when the target is inside, 0 otherwise.
 */
int isTargetInAttackBox(WORK *pEm, WORK *pOm) {
    SVECTOR probe;
    int offX;
    int offZ;
    int absOffX;
    int absOffZ;
    int halfW;
    int halfD;

    probe.vx = (short) ((pEm->At_w * 0x87) / 100) + 0x80;
    probe.vz = 0;
    Rot_vector(pEm->Cdir_y, &probe, &probe);
    probe.vx += pEm->Pos_x;
    probe.vz += pEm->Pos_z;
    offX = pOm->Pos_x - pEm->Pos_x;
    offZ = pOm->Pos_z - pEm->Pos_z;
    halfW = pOm->AtW - 0x80;
    halfD = pOm->AtD - 0x80;
    if (((unsigned int) (offX + halfW) > (unsigned int) (halfW * 2)) && ((unsigned int) (offZ + halfD) > (unsigned int) (halfD * 2))) {
        return 0;
    }
    absOffX = abs(offX);
    absOffZ = abs(offZ);
    if (absOffZ < absOffX) {
        offX = probe.vx - pOm->AtX;
        offZ = pEm->Pos_z - pOm->AtZ;
    } else {
        offX = pEm->Pos_x - pOm->AtX;
        offZ = probe.vz - pOm->AtZ;
    }
    if ((unsigned int) (offX + halfW) <= (unsigned int) (halfW * 2)) {
        return (unsigned int) (offZ + halfD) <= (unsigned int) (halfD * 2);
    }
    return 0;
}
