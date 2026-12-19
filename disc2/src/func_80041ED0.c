typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
#define VOID void
#define ONE 4096
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;
typedef struct MODEL_WORK
{
    ULONG Attribute;
    ULONG* pTmd;
    ULONG* pPacket;
    ULONG* pTmd2;
    ULONG* pPacket2;
    SHORT M[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    MATRIX Workm;
    SHORT Cdir_x;
    SHORT Cdir_y;
    SHORT Cdir_z;
    USHORT dummy01;
    ULONG Poly_rgb;
    ULONG* pSuper;
} MODEL_WORK;
typedef struct ATTACK_WORK
{
    SHORT Off_x;
    SHORT Off_z;
    SHORT R_x;
    SHORT Half_R_z;
} ATTACK_WORK;
VOID func_8002CEB0(MATRIX*, MATRIX*, MATRIX*);
VOID func_8008DB5C(MATRIX*, SVECTOR*, SVECTOR*);
VOID func_8008D67C(MATRIX*, MATRIX*, MATRIX*);
VOID func_8008E1AC(SVECTOR*, MATRIX*);
/**
 * Tests whether a target point lies inside the oriented attack box described by ATTACK_WORK: it builds
 * the box frame from the owner's facing angle and position, rotates the box edges and the target into
 * that frame, and returns 1 when the point is inside the box (sign test on the resulting edge matrix),
 * 0 otherwise. Called from checkEnemyWeaponHit.
 */
ULONG func_80041ED0(VECTOR* pH, SHORT Cdir_y, VECTOR* pT, ATTACK_WORK* pAt)
{
    SVECTOR Tsvm;      // func_8008DB5C input
    SVECTOR Tsvck0;    // edge along R_x, rotated
    SVECTOR Tsvck1;    // edge along Half_R_z * 2, rotated
    SVECTOR Tsvp0;     // base corner (quarter scale), then pT minus it
    SVECTOR Tsvp1;     // corner at the end of the R_x edge, then pT minus it
    SVECTOR Tsvp2;     // corner at the end of the Z edge, then pT minus it
    MATRIX Tm1;        // box offset, then the edge matrix of the sign test
    MATRIX Tm2;        // box offset in the world, then the target-minus-corner matrix
    MATRIX M;          // frame rotation from Cdir_y, positioned at pH
    SVECTOR Sv;        // angles (0, Cdir_y, 0) for func_8008E1AC

    *(LONG*)&Tm1.m[0][0] = ONE;
    *(LONG*)&Tm1.m[0][2] = 0;
    *(LONG*)&Tm1.m[1][1] = ONE;
    *(LONG*)&Tm1.m[2][0] = 0;
    *(LONG*)&Tm1.m[2][2] = ONE;
    Tm1.t[0] = pAt->Off_x;
    Tm1.t[1] = 0;
    Tm1.t[2] = -pAt->Off_z - pAt->Half_R_z * 4;
    Sv.vx = 0;
    Sv.vy = Cdir_y;
    Sv.vz = 0;
    func_8008E1AC(&Sv, &M);
    M.t[0] = pH->vx;
    M.t[1] = 0;
    M.t[2] = pH->vz;
    func_8002CEB0(&M, &Tm1, &Tm2);
    Tsvp0.vx = Tm2.t[0] >> 2;
    Tsvp0.vy = 0;
    Tsvp0.vz = Tm2.t[2] >> 2;

    *(LONG*)&Tsvm.vx = pAt->R_x;
    *(LONG*)&Tsvm.vz = 0;
    func_8008DB5C(&M, &Tsvm, &Tsvck0);

    *(LONG*)&Tsvm.vx = 0;
    *(LONG*)&Tsvm.vz = pAt->Half_R_z * 2;
    func_8008DB5C(&M, &Tsvm, &Tsvck1);

    *(LONG*)&Tsvp1.vx = Tsvp0.vx + Tsvck0.vx;
    Tsvp1.vz = Tsvp0.vz + Tsvck0.vz;

    *(LONG*)&Tsvp2.vx = Tsvp0.vx + Tsvck1.vx;
    Tsvp2.vz = Tsvp0.vz + Tsvck1.vz;

    *(LONG*)&Tsvp0.vx = (pT->vx >> 2) - Tsvp0.vx;
    Tsvp0.vz = (pT->vz >> 2) - Tsvp0.vz;
    *(LONG*)&Tsvp1.vx = (pT->vx >> 2) - Tsvp1.vx;
    Tsvp1.vz = (pT->vz >> 2) - Tsvp1.vz;
    *(LONG*)&Tsvp2.vx = (pT->vx >> 2) - Tsvp2.vx;
    Tsvp2.vz = (pT->vz >> 2) - Tsvp2.vz;

    *(LONG*)&Tm1.m[0][0] = Tsvck0.vx;
    Tm1.m[0][2] = Tsvck0.vz;
    Tm1.m[1][0] = Tsvck1.vx;
    *(LONG*)&Tm1.m[1][1] = Tsvck1.vz << 16;

    Tm2.m[0][0] = Tsvp0.vx;
    Tm2.m[0][1] = Tsvp1.vx;
    *(LONG*)&Tm2.m[0][2] = Tsvp2.vx;
    *(LONG*)&Tm2.m[1][1] = 0;
    Tm2.m[2][0] = Tsvp0.vz;
    Tm2.m[2][1] = Tsvp1.vz;
    Tm2.m[2][2] = Tsvp2.vz;
    func_8008D67C(&Tm1, &Tm2, &Tm1);

    if ((Tm1.m[0][0] & 0x8000) != (Tm1.m[0][1] & 0x8000) && (Tm1.m[1][0] & 0x8000) != (Tm1.m[1][2] & 0x8000))
    {
        return 1;
    }
    return 0;
}
