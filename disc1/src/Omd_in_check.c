typedef struct {
    int vx;
    int vy;
    int vz;
} VECTOR;

typedef struct {
    int X;
    int Y;
    int Z;
    unsigned short W;
    unsigned short D;
    short Ofs_x;
    short Ofs_z;
    unsigned char pad14[6];
    unsigned short At_h;
} AT_DATA;

typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x84 - 4];
    AT_DATA Atd[1];
    unsigned char pad2[0x1F8 - 0x84 - 0x1C];
} OM_WORK;

/**
 * Box hit test: checks whether point pVec lies inside the XZ box of pOm's first AT_DATA entry with
 * half-extents W+radius and D+radius, and when checkHeight is set also within height At_h-1. Returns 1
 * on a hit, 0 otherwise.
 */
unsigned int Omd_in_check(VECTOR *pVec, OM_WORK *pOm, int radius, unsigned int checkHeight) {
    int rangeX;
    int rangeZ;
    int rangeY;
    int offsetX;
    int offsetZ;
    int offsetY;

    offsetX = pVec->vx - pOm->Atd[0].X;
    offsetZ = pVec->vz - pOm->Atd[0].Z;
    rangeX = (unsigned int) pOm->Atd[0].W + radius;
    rangeZ = (unsigned int) pOm->Atd[0].D + radius;
    if ((unsigned int) (offsetX + rangeX) > (unsigned int) (rangeX * 2) || (unsigned int) (offsetZ + rangeZ) > (unsigned int) (rangeZ * 2)) {
        return 0;
    }
    if (checkHeight == 0) {
        return 1;
    }
    offsetY = pVec->vy - pOm->Atd[0].Y;
    rangeY = pOm->Atd[0].At_h - 1;
    if (rangeY < 0 || (unsigned int) (offsetY + rangeY) > (unsigned int) (rangeY * 2 + 1)) {
        return 0;
    }
    return 1;
}
