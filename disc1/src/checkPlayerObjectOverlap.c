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
 * Tests whether the player's rotated extent (facing direction plus body width) overlaps a room
 * object's box. Returns nonzero when the player is within the object's X/Z extent, picking the tighter
 * axis from the absolute offsets.
 */
int checkPlayerObjectOverlap(WORK *pEm, WORK *pOm) {
    SVECTOR topVec;
    int dx;
    int dz;
    int absDx;
    int absDz;
    int halfW;
    int halfD;

    topVec.vx = (short) ((pEm->At_w * 0x78) / 100) + 0x80;
    topVec.vz = 0;
    Rot_vector(pEm->Cdir_y, &topVec, &topVec);
    topVec.vx += pEm->Pos_x;
    topVec.vz += pEm->Pos_z;
    halfW = pOm->AtW - 0x80;
    halfD = pOm->AtD - 0x80;
    dx = pOm->Pos_x - pEm->Pos_x;
    dz = pOm->Pos_z - pEm->Pos_z;
    if (((unsigned int) (dx + halfW) > (unsigned int) (halfW * 2)) && ((unsigned int) (dz + halfD) > (unsigned int) (halfD * 2))) {
        return 0;
    }
    absDx = abs(dx);
    absDz = abs(dz);
    if (absDz < absDx) {
        dx = topVec.vx - pOm->AtX;
        dz = pEm->Pos_z - pOm->AtZ;
        halfD += pEm->AtW;
    } else {
        dx = pEm->Pos_x - pOm->AtX;
        dz = topVec.vz - pOm->AtZ;
        halfW += pEm->AtW;
    }
    if ((unsigned int) (dx + halfW) <= (unsigned int) (halfW << 1)) {
        return (unsigned int) (dz + halfD) <= (unsigned int) (halfD << 1);
    }
    return 0;
}
