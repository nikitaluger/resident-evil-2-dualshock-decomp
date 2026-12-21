/* identical to func_80038950 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Checks whether a world position lies within an object model's first Atd collision box, expanded by
 * radius in XZ. When checkHeight is nonzero, also rejects positions outside the box's vertical range.
 */
unsigned int checkOmAtdOverlap(VECTOR *pos, OM_WORK *om, int radius, unsigned int checkHeight) {
    int extentX;
    int extentZ;
    int extentY;
    int dx;
    int dz;
    int dy;

    dx = pos->vx - om->Atd[0].X;
    dz = pos->vz - om->Atd[0].Z;
    extentX = (unsigned int) om->Atd[0].W + radius;
    extentZ = (unsigned int) om->Atd[0].D + radius;
    if ((unsigned int) (dx + extentX) > (unsigned int) (extentX * 2) || (unsigned int) (dz + extentZ) > (unsigned int) (extentZ * 2)) {
        return 0;
    }
    if (checkHeight == 0) {
        return 1;
    }
    dy = pos->vy - om->Atd[0].Y;
    extentY = om->Atd[0].At_h - 1;
    if (extentY < 0 || (unsigned int) (dy + extentY) > (unsigned int) (extentY * 2 + 1)) {
        return 0;
    }
    return 1;
}
