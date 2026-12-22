/* identical to func_80035F68 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    UCHAR pad2[0x154 - 0x108];
    USHORT Status_flg;
    UCHAR pad3[0x1E4 - 0x156];
    OBJ_MODEL_WORK* pOn_om;
    ULONG nOba;
    UCHAR pad4[0x214 - 0x1EC];
    ULONG Free[12];
} ENEMY_WORK;
typedef struct PLAYER_WORK
{
    ULONG Be_flg;
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR pad0[0x106 - 0x8];
    UCHAR nFloor;
    UCHAR pad1[0x154 - 0x107];
    USHORT Status_flg;
    UCHAR pad2[0x1E4 - 0x156];
    OBJ_MODEL_WORK* pOn_om;
    UCHAR pad3[0x21C - 0x1E8];
} PLAYER_WORK;
typedef struct GLOBAL
{
    UCHAR pad0[0x214C];
    ENEMY_WORK** ppEnemy_end;
    UCHAR pad1[0x39F0 - 0x2150];
    ULONG Status_flg;
    ULONG Stop_flg;
    UCHAR pad2[0x3A10 - 0x39F8];
    PLAYER_WORK Player;
    ENEMY_WORK* pEnemy[34];
    UCHAR pad3[0x413C - 0x3C2C - 34 * 4];
    OBJ_MODEL_WORK Ob_model[32];
    OBJ_MODEL_WORK* pObj_work_end;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
#define StopFlag(mask) (G.Stop_flg & (mask))
#define STOP_OM 0x08000000UL
#define STAT_OM_MOVE 0x2000UL
#define STATUS_FLG_BIT9 0x200U
#define STATUS_FLG_BIT10 0x400U
#define PL_R1_MV_WALK 1
#define PL_R1_MV_PUSH 10
#define OM_ENABLED 1
#define OM_NO_COLLISION 2
#define OM_PLAYER_PUSH 0x80
#define OM_MO 0x200
#define OM_BOX 2
#define OM_FALL_IDLE 0
#define OM_FALL_START 1
#define SCA_OM 0x4000
#define SCA_NO_PUSH 0x100
#define SCA_HIT_SOLID 0x01
#define SCA_HIT_DROP 0x04
#define OMA_CK_PUSH_EM 0
#define OMA_CK_PUSH_OM 1
#define OMA_CK_HIT_ONLY 2
#define EM_BE_ENABLED 1
VOID updateCcParts(VOID);
VOID unusedObjectModelInteraction(ENEMY_WORK* pEm);
VOID updateObjectModelFall(OBJ_MODEL_WORK* pOm);
VOID omaSetAt(OBJ_MODEL_WORK* pOm);
ULONG checkObjectModelCollision(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm, ULONG Flg);
ULONG checkPlayerObjectOverlap(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);
VOID objEnemySlideCorrection(ENEMY_WORK* pEm, OBJ_MODEL_WORK* pOm);
ULONG scaCheckHitObjectModel(OBJ_MODEL_WORK* pOm, ULONG Att, ULONG Exclude);
VOID setupBoxFallDirection(OBJ_MODEL_WORK* pOm);
ULONG resolveObjectOverlap(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2);
/**
 * Updates active object models each frame, resolving player/enemy collisions and push movement, and
 * applies box-fall and push-state transitions.
 */
VOID updateObjectModelInteractions(VOID)
{
    GLOBAL* pG = &G;         // alias for G
    OBJ_MODEL_WORK* pOm;     // current object
    OBJ_MODEL_WORK* pOm2;    // other object tested against the pushed one
    OBJ_MODEL_WORK* pHit_om; // the object the player is pushing
    ENEMY_WORK** ppEm;       // enemy list cursor (slot 0 is the player)
    SHORT Bak_pos_x;         // pushed object X before the push
    SHORT Bak_pos_z;         // pushed object Z before the push
    ULONG Hit_cnt;           // objects touching the player, then the blockers of the pushed object

    if (StopFlag(STOP_OM))
    {
        return;
    }

    Hit_cnt = 0;
    G.Status_flg &= ~STAT_OM_MOVE;
    pHit_om = NULL;
    updateCcParts();
    unusedObjectModelInteraction((ENEMY_WORK*)&pG->Player);

    for (pOm = pG->Ob_model; pOm != pG->pObj_work_end; pOm++)
    {
        if ((pOm->Be_flg & OM_ENABLED) != 0)
        {
            if (pOm->Id == OM_BOX)
            {
                updateObjectModelFall(pOm);
            }
            omaSetAt(pOm);
            pOm->nFloor = pOm->Pos_y / -0x708;
            if ((pG->Player.Routine_1 != PL_R1_MV_WALK) && (pG->Player.Routine_1 != PL_R1_MV_PUSH))
            {
                pOm->Push_cnt = 0;
            }

            for (ppEm = pG->pEnemy + 1; ppEm != pG->ppEnemy_end; ppEm++)
            {
                if (((*ppEm)->Be_flg & EM_BE_ENABLED) != 0)
                {
                    checkObjectModelCollision(*ppEm, pOm, OMA_CK_PUSH_EM);
                }
            }

            if ((pOm->Be_flg & OM_MO) != 0)
            {
                checkObjectModelCollision((ENEMY_WORK*)&pG->Player, pOm, OMA_CK_PUSH_OM);
            }
            else if (pOm != pG->Player.pOn_om)
            {
                if (checkObjectModelCollision((ENEMY_WORK*)&pG->Player, pOm, OMA_CK_HIT_ONLY) != 0)
                {
                    Hit_cnt++;
                    if ((pG->Player.nFloor == pOm->nFloor) && (checkPlayerObjectOverlap((ENEMY_WORK*)&pG->Player, pOm) != 0))
                    {
                        pHit_om = pOm;
                    }
                }
            }
            else
            {
                objEnemySlideCorrection((ENEMY_WORK*)&pG->Player, pOm);
            }

            // an idle box starts to fall when Sca_ck_hit_om reports SCA_HIT_DROP
            if ((pOm->Id == OM_BOX) && (pOm->Routine_0 == OM_FALL_IDLE) && ((scaCheckHitObjectModel(pOm, SCA_OM, SCA_NO_PUSH) & SCA_HIT_DROP) != 0))
            {
                setupBoxFallDirection(pOm);
                pOm->Routine_0 = OM_FALL_START;
            }
        }
        pOm->Water = 0;
    }

    // the player pushes one pushable object: from the 6th frame of Push_cnt the move is tested against
    // the room, enemies and other objects. the 6th frame only sets STAT_OM_MOVE and restores the
    // position, from the 7th an unblocked move is kept. a blocked move resets Push_cnt
    if ((Hit_cnt == 1) && (pHit_om != NULL))
    {
        pOm = pHit_om;
        if ((pOm->Be_flg & OM_NO_COLLISION) == 0)
        {
            if ((pOm->Be_flg & OM_PLAYER_PUSH) != 0)
            {
                Bak_pos_x = (SHORT)pOm->Pos_x;
                Bak_pos_z = (SHORT)pOm->Pos_z;
                if (5 < ++pOm->Push_cnt)
                {
                    checkObjectModelCollision((ENEMY_WORK*)&pG->Player, pOm, OMA_CK_PUSH_OM);
                    if ((scaCheckHitObjectModel(pOm, SCA_OM, 0) & SCA_HIT_SOLID) == 0)
                    {
                        Hit_cnt = 0;
                        for (ppEm = pG->pEnemy + 1; ppEm != pG->ppEnemy_end; ppEm++)
                        {
                            if (((*ppEm)->Be_flg & EM_BE_ENABLED) != 0)
                            {
                                Hit_cnt += checkObjectModelCollision(*ppEm, pOm, OMA_CK_PUSH_OM);
                            }
                        }
                        for (pOm2 = pG->Ob_model; pOm2 != pG->pObj_work_end; pOm2++)
                        {
                            if ((pOm != pOm2) && ((pOm2->Be_flg & OM_ENABLED) != 0))
                            {
                                Hit_cnt += resolveObjectOverlap(pOm2, pOm);
                            }
                        }
                        if (Hit_cnt == 0)
                        {
                            G.Status_flg |= STAT_OM_MOVE;
                            if (pOm->Push_cnt != 6)
                            {
                                pOm->Push_cnt = 7;
                                goto no_push;
                            }
                            goto restore;
                        }
                    }
                    pOm->Push_cnt = 0;
                }
restore:
                pOm->Pos_x = Bak_pos_x;
                pOm->Pos_z = Bak_pos_z;
                omaSetAt(pOm);
                scaCheckHitObjectModel(pOm, SCA_OM, 0);
            }
        }
    }

no_push:
    for (pOm = pG->Ob_model; pOm != pG->pObj_work_end; pOm++)
    {
        if ((pOm->Be_flg & OM_ENABLED) != 0)
        {
            checkObjectModelCollision((ENEMY_WORK*)&pG->Player, pOm, OMA_CK_PUSH_EM);
        }
        pOm->Sca_old_x = (SHORT)pOm->Atd[0].X;
        pOm->Sca_old_z = (SHORT)pOm->Atd[0].Z;
    }

    if (pG->Player.pOn_om == NULL)
    {
        pG->Player.Status_flg &= ~(STATUS_FLG_BIT9 | STATUS_FLG_BIT10);
    }
}
