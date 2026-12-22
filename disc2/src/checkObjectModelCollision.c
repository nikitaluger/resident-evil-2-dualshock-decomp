/* identical to func_80036EF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;
typedef struct { SHORT m[3][3]; SHORT pad; LONG t[3]; } MATRIX;
typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct AT_DATA
{
    LONG X;
    LONG Y;
    LONG Z;
    USHORT W;
    USHORT D;
    SHORT Ofs_x;
    SHORT Ofs_z;
    SHORT Ofs_y;
    USHORT At_w;
    USHORT At_d;
    USHORT At_h;
    SHORT Atw_x;
    SHORT Atw_z;
} AT_DATA;
typedef struct SCA_DATA { UCHAR pad[0x40]; } SCA_DATA;
typedef struct PARTS_W { UCHAR pad[0xAC]; } PARTS_W;
typedef struct OBJ_MODEL_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR At_obj_no;
    UCHAR At_sce_no;
    UCHAR Work_no;
    UCHAR At_em_no;
    USHORT At_em_flg;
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
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    ULONG* pKan_t_ptr;
    SHORT Water;
    USHORT Type;
    ULONG Sca_info;
    SCA_DATA* pSca_hit_data;
    SHORT Sca_old_x;
    SHORT Sca_old_z;
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    UCHAR Push_cnt;
    UCHAR Free0;
    PARTS_W* pSin_parts_ptr;
    PARTS_W Parts;
} OBJ_MODEL_WORK;
typedef struct ENEMY_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;
    UCHAR Sc_id;
    UCHAR At_obj_no;
    UCHAR At_sce_no;
    UCHAR Work_no;
    UCHAR At_em_no;
    USHORT At_em_flg;
    UCHAR pad0[0x38 - 0x10];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    UCHAR pad1[0x84 - 0x50];
    AT_DATA Atd[4];
    UCHAR pad2[0x200 - 0x104];
} ENEMY_WORK;
extern OBJ_MODEL_WORK gObjectModelWork[32];
extern ULONG gObjEmYOverlapOld;
#define Y_flg_old gObjEmYOverlapOld
#define EM_BE_OBJ_INTERACT 0x40
#define OM_ENABLED 1
#define OM_NO_COLLISION 2
#define OMA_CK_PUSH_EM 0
#define OMA_CK_PUSH_OM 1
#define OMA_CK_HIT_ONLY 2
#define OutsideExtent(ofs, half) ((ULONG)((ofs) + (half)) > (ULONG)((half) * 2))
#define InsideExtent(ofs, half) ((ULONG)((ofs) + (half)) < (ULONG)((half) * 2))
#define BitsTurnedOn(now, old) (((old) ^ (now)) & (now))
/**
 * Tests an object model's box against an enemy's box and, in the push modes, moves them apart along
 * the axis of least overlap, recording the hit on both works. Returns 0 when the boxes miss or the
 * interaction is disabled, 1 on a hit, and 1 immediately in hit-only mode.
 */
ULONG checkObjectModelCollision(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Flg)
{
    // Y_flg_old is global gObjEmYOverlapOld

    LONG Dx;    // object box X minus enemy box X
    LONG Dy;    // object box Y minus enemy box Y
    LONG Dz;    // object box Z minus enemy box Z
    LONG Wx;    // combined half-extent of both boxes on X
    LONG Wy;    // combined half-height of both boxes
    LONG Wz;    // combined half-extent of both boxes on Z
    LONG Y_flg; // 1 while the boxes overlap vertically
    LONG Dold;  // object Y minus enemy Y at the previous-frame positions
    LONG Dd;    // enemy box coordinate minus its previous-frame value on the axis
    LONG Push;  // signed distance that moves the pushed one out of the overlap

    if (pEm->Be_flg & EM_BE_OBJ_INTERACT)
    {
        return 0;
    }
    if (pOm->Be_flg & OM_NO_COLLISION)
    {
        return 0;
    }

    Dx = pOm->Atd[0].X - pEm->Atd[0].X;
    Dz = pOm->Atd[0].Z - pEm->Atd[0].Z;
    // Wz holds the enemy At_w until the object D is added
    Wz = pEm->Atd[0].At_w;
    Wx = Wz + pOm->Atd[0].W;
    Wz += pOm->Atd[0].D;
    if (OutsideExtent(Dx, Wx))
    {
        return 0;
    }
    if (OutsideExtent(Dz, Wz))
    {
        return 0;
    }

    Dy = pOm->Atd[0].Y - pEm->Atd[0].Y;
    Wy = pEm->Atd[0].At_h + pOm->Atd[0].At_h;
    Y_flg = InsideExtent(Dy, Wy);
    if (!Y_flg)
    {
        return 0;
    }

    if (Flg == OMA_CK_HIT_ONLY)
    {
        return 1;
    }

    pEm->At_obj_no = pOm - gObjectModelWork;
    pOm->At_em_no = pEm->Work_no;

    Dold = pOm->Old_y2 - pEm->Old_y2;
    Y_flg_old = InsideExtent(Dold, Wy);

    // the objects overlap vertically now but did not last frame: resolve on the Y axis
    if (BitsTurnedOn(Y_flg, Y_flg_old))
    {
        if (Flg != OMA_CK_PUSH_EM)
        {
            pOm->Pos_y = pEm->Atd[0].Y - pOm->Atd[0].Ofs_y + (Dy < 0 ? -Wy : Wy);
            pOm->Atd[0].Y = pOm->Pos_y + pOm->Atd[0].Ofs_y;
        }
        else
        {
            pEm->Pos_y = pOm->Atd[0].Y - pEm->Atd[0].Ofs_y + (Dy < 0 ? Wy + 1 : -Wy);
            pEm->Atd[0].Y = pEm->Pos_y + pEm->Atd[0].Ofs_y;
        }
    }
    else
    {
        // resolve on a horizontal axis
        if (OutsideExtent(pOm->Atd[0].X - pEm->Old_x2, Wx))
        {
            // the box was already outside the enemy's previous-frame box on X
            Wx++;
            Dd = pEm->Atd[0].X - pEm->Old_x2;
            if (Flg != OMA_CK_PUSH_EM)
            {
                Push = pEm->Atd[0].X + (Dd < 0 ? -Wx : Wx) - pOm->Atd[0].X;
                pOm->Atd[0].X += Push;
                pOm->Pos_x += Push;
            }
            else
            {
                Push = pOm->Atd[0].X + (Dd < 0 ? Wx : -Wx) - pEm->Atd[0].X;
                pEm->Atd[0].X += Push;
                pEm->Pos_x += Push;
            }
            return 1;
        }
        else if (OutsideExtent(pOm->Atd[0].Z - pEm->Old_z2, Wz))
        {
            Wz++;
            Dd = pEm->Atd[0].Z - pEm->Old_z2;
            if (Flg != OMA_CK_PUSH_EM)
            {
                Push = pEm->Atd[0].Z + (Dd < 0 ? -Wz : Wz) - pOm->Atd[0].Z;
                pOm->Atd[0].Z += Push;
                pOm->Pos_z += Push;
            }
            else
            {
                Push = pOm->Atd[0].Z + (Dd < 0 ? Wz : -Wz) - pEm->Atd[0].Z;
                pEm->Atd[0].Z += Push;
                pEm->Pos_z += Push;
            }
        }
        else
        {
            if (abs(Dx * Wz) > abs(Dz * Wx))
            {
                Wx++;
                if (Flg != OMA_CK_PUSH_EM)
                {
                    Push = pEm->Atd[0].X + (Dx < 0 ? -Wx : Wx) - pOm->Atd[0].X;
                    pOm->Atd[0].X += Push;
                    pOm->Pos_x += Push;
                }
                else
                {
                    Push = pOm->Atd[0].X + (Dx < 0 ? Wx : -Wx) - pEm->Atd[0].X;
                    pEm->Atd[0].X += Push;
                    pEm->Pos_x += Push;
                }
            }
            else
            {
                Wz++;
                if (Flg != OMA_CK_PUSH_EM)
                {
                    Push = pEm->Atd[0].Z + (Dz < 0 ? -Wz : Wz) - pOm->Atd[0].Z;
                    pOm->Atd[0].Z += Push;
                    pOm->Pos_z += Push;
                }
                else
                {
                    Push = pOm->Atd[0].Z + (Dz < 0 ? Wz : -Wz) - pEm->Atd[0].Z;
                    pEm->Atd[0].Z += Push;
                    pEm->Pos_z += Push;
                }
            }
        }
    }
    return 1;
}
