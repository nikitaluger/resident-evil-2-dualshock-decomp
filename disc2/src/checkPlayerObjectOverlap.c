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
} ActorWork;

void rotateVectorByDir(short, SVECTOR *, SVECTOR *);
int abs(int);

/**
 * Checks whether the attack box of `pObject` overlaps the player/actor `pEm`.
 * The player's facing rotates its reach offset, and the object's box is
 * expanded by the player's attack width along the dominant axis; returns
 * non-zero when the two boxes overlap on both axes.
 */
int checkPlayerObjectOverlap(ActorWork *pEm, ActorWork *pObject) {
    SVECTOR reach;
    int deltaX;
    int deltaZ;
    int absX;
    int absZ;
    int halfW;
    int halfD;

    reach.vx = (short) ((pEm->At_w * 0x78) / 100) + 0x80;
    reach.vz = 0;
    rotateVectorByDir(pEm->Cdir_y, &reach, &reach);
    reach.vx += pEm->Pos_x;
    reach.vz += pEm->Pos_z;
    halfW = pObject->AtW - 0x80;
    halfD = pObject->AtD - 0x80;
    deltaX = pObject->Pos_x - pEm->Pos_x;
    deltaZ = pObject->Pos_z - pEm->Pos_z;
    if (((unsigned int) (deltaX + halfW) > (unsigned int) (halfW * 2)) && ((unsigned int) (deltaZ + halfD) > (unsigned int) (halfD * 2))) {
        return 0;
    }
    absX = abs(deltaX);
    absZ = abs(deltaZ);
    if (absZ < absX) {
        deltaX = reach.vx - pObject->AtX;
        deltaZ = pEm->Pos_z - pObject->AtZ;
        halfD += pEm->AtW;
    } else {
        deltaX = pEm->Pos_x - pObject->AtX;
        deltaZ = reach.vz - pObject->AtZ;
        halfW += pEm->AtW;
    }
    if ((unsigned int) (deltaX + halfW) <= (unsigned int) (halfW << 1)) {
        return (unsigned int) (deltaZ + halfD) <= (unsigned int) (halfD << 1);
    }
    return 0;
}
