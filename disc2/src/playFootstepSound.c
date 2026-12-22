/* identical to func_8005C040 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
#define VOID void
#define PLD_0D 0x0D
#define PLD_0F 0x0F
#define PLD_COUNT 0x10
#define PARTS_FOOT_R 4
#define STEP_WALK 0
#define STEP_RUN 1
#define SOUND_CORE_WALK_NO 11
#define SE_BANK_ROOM 2
#define SE_BANK_CORE 4
#define SE_3D 1
#define ANGLE_90 0x400
#define ANGLE_270 0xC00

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;
typedef struct PARTS_W
{
    ULONG Be_flg;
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
    UCHAR Parts_no;
    SCHAR Timer1;
    signed char Timer2;
    UCHAR Sabun_flg;
    SHORT Rot_x;
    SHORT Rot_y;
    SHORT Rot_z;
    SHORT Sabun_cnt0;
    SHORT Timer0;
    SHORT Timer3;
    ULONG* pSa_dat_head;
    SHORT Size_x;
    SHORT Size_y;
    SHORT Size_z;
    SHORT dummy03;
    ULONG* pOya_parts;
    SHORT Free[10];
} PARTS_W;
typedef struct ENEMY_WORK
{
    UCHAR pad0[8];
    UCHAR Id;
    UCHAR pad1[0x38 - 0x09];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    UCHAR pad2[0x106 - 0x44];
    UCHAR nFloor;
    UCHAR pad3[0x10C - 0x107];
    SHORT Water;
    UCHAR pad4[0x198 - 0x10E];
    PARTS_W* pSin_parts_ptr;
    UCHAR pad5[0x1E4 - 0x19C];
    ULONG* pOn_om;
} ENEMY_WORK;

typedef struct EDT_TABLE_WORK
{
    UCHAR id_check;
    UCHAR pan_prog;
    UCHAR tone_pri;
    UCHAR monopoly;
} EDT_TABLE_WORK;
typedef struct VagAtr
{
    unsigned char prior;
    unsigned char mode;
    unsigned char vol;
    unsigned char pan;
    unsigned char center;
    unsigned char shift;
    unsigned char min;
    unsigned char max;
    unsigned char vibW;
    unsigned char vibT;
    unsigned char porW;
    unsigned char porT;
    unsigned char pbmin;
    unsigned char pbmax;
    unsigned char reserved1;
    unsigned char reserved2;
    unsigned short adsr1;
    unsigned short adsr2;
    short prog;
    short vag;
    short reserved[4];
} VagAtr;
typedef struct SEENTRY { UCHAR Pri; UCHAR Vch; } SEENTRY;
typedef struct REQUEST
{
    CHAR Be_flg;
    CHAR SENo;
    UCHAR Unk_02[2];
    SHORT Vid;
    SHORT Pno;
    SHORT Tno;
    SHORT Not;
    SHORT Fin;
    SHORT Vol;
    SHORT Vor;
    SHORT flg_3D;
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
} REQUEST;

extern EDT_TABLE_WORK* gEdtTable[6];
extern SCHAR gVabId[16];
extern ULONG* gVabHeadTable[8];
extern UCHAR gReverbFlag;
extern SEENTRY gSeChannel[24];
extern REQUEST gSeRequest[24];
typedef struct { UCHAR pad[0x3A86]; SHORT Cdir_y; } GLOBAL_TAIL;
extern GLOBAL_TAIL gGpuWork;
#define GDIR (gGpuWork.Cdir_y)

#define pEdt_adr gEdtTable
#define Vab_id gVabId
#define pVh_tbl gVabHeadTable
#define Reverb_flg gReverbFlag
#define Se_pri gSeChannel
#define Entory gSeRequest

#define EspCallMacro(id, move, clut, mag, dir_y, pmat, svec) espCall((((ULONG)(id)) << 24) | (((ULONG)(((clut) << 3) + (move))) << 16) | (ULONG)(mag), dir_y, pmat, svec)

INT getFloorSoundId(LONG, LONG, ULONG);
void padVibFadeSet(LONG, LONG, LONG, LONG);
UCHAR espCall(ULONG, LONG, MATRIX*, SVECTOR*);
UCHAR checkSePriority(UCHAR, UCHAR);
INT randByte(VOID);

/**
 * Queues the footstep sound effect for one step of a character: it picks the EDT entry and VAB bank
 * (room bank, or the core bank for player Id 0x0D), computes the step index from the floor or water
 * state, and fills a 3D SE request. In water it also spawns the splash effects and pad vibration
 * around the foot part.
 */
VOID playFootstepSound(INT No, INT Lr, ENEMY_WORK* pEm)
{
    USHORT no = No;                  // step number, narrowed from No
    USHORT lr = Lr;                  // foot, narrowed from Lr
    register USHORT kutu;            // base EDT entry: getFloorSoundId result, SOUND_CORE_WALK_NO for Id 0x0D, 0x1A in water
    register ULONG Pno;              // program number from the EDT entry
    register ULONG Tno;              // tone number from the EDT entry
    register ULONG Sch;              // SE channel of this step
    register ULONG Pri;              // EDT priority nibble
    register LONG Vid;               // VAB id of the footstep bank
    SVECTOR stsvec;                  // splash effect offset from the foot part
    register UCHAR* pVh;             // VAB header of the footstep bank
    register VagAtr* pVag;           // tone attribute of the SE in the VAB header
    register EDT_TABLE_WORK* pSseff; // EDT table of the footstep bank, then the selected entry
    register REQUEST* pReq;          // request record being filled
    register PARTS_W* pParts;        // part 1 of the work, splash origin for either foot
    USHORT floor_mask;               // kutu & 0x7F, added to no to pick the EDT entry (entry 6 while pOn_om is set)

    if (pEm->Id == PLD_0D)
    {
        Sch = (lr != PARTS_FOOT_R);
        pSseff = pEdt_adr[SE_BANK_CORE];
        Vid = ((SCHAR*)Vab_id)[SE_BANK_CORE];
        kutu = SOUND_CORE_WALK_NO;
        pVh = (UCHAR*)pVh_tbl[SE_BANK_CORE];
    }
    else
    {
        kutu = getFloorSoundId(pEm->Pos_x, pEm->Pos_z, pEm->nFloor);
        pSseff = pEdt_adr[SE_BANK_ROOM];
        Vid = ((SCHAR*)Vab_id)[SE_BANK_ROOM];
        pVh = (UCHAR*)pVh_tbl[SE_BANK_ROOM];
        if (pEm->Id >= PLD_COUNT)
        {
            Sch = (lr == PARTS_FOOT_R) ? 2 : 3;
        }
        else
        {
            Sch = (lr != PARTS_FOOT_R);
        }
    }
    // in water: room bank, pad vibration and splash effects, whose direction always comes from GDIR
    if (pEm->Water)
    {
        kutu = 0x1A;
        pParts = pEm->pSin_parts_ptr;
        pSseff = pEdt_adr[SE_BANK_ROOM];
        Vid = ((SCHAR*)Vab_id)[SE_BANK_ROOM];
        pParts++;
        pVh = (UCHAR*)pVh_tbl[SE_BANK_ROOM];
        stsvec.vy = pEm->Water - pParts->Workm.t[1];
        if (lr == PARTS_FOOT_R)
        {
            stsvec.vz = -160;
        }
        else
        {
            stsvec.vz = 160;
        }
        if (pEm->Id == PLD_0F)
        {
            if (stsvec.vy < 500)
            {
                pVag = (VagAtr*)STEP_RUN;    // keeps STEP_RUN in the register pVag gets later
                if (no == STEP_WALK)
                {
                    padVibFadeSet(1, 130, 100, 0);
                    padVibFadeSet(9, 85, 10, 1);
                }
                if (no == (ULONG)pVag)
                {
                    padVibFadeSet(3, 50, 100, 0);
                    padVibFadeSet(5, 85, 0, 3);
                }
            }
            stsvec.vy += 100;
            if (no == STEP_WALK)
            {
                stsvec.vx = 100;
                EspCallMacro(0x1A, 0, 0, 0xE00, GDIR, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                EspCallMacro(0x1A, 0, 0, 0xC00, GDIR + ANGLE_90, &pParts->Workm, &stsvec);
                EspCallMacro(0x1A, 0, 0, 0xC00, GDIR + ANGLE_270, &pParts->Workm, &stsvec);
            }
            if (no == STEP_RUN)
            {
                stsvec.vx = 300;
                EspCallMacro(0x1A, 0, 0, 0x1200, GDIR, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                EspCallMacro(0x1A, 0, 0, 0xE00, GDIR + ANGLE_90, &pParts->Workm, &stsvec);
                EspCallMacro(0x1A, 0, 0, 0xE00, GDIR + ANGLE_270, &pParts->Workm, &stsvec);
            }
        }
        else
        {
            if (stsvec.vy < 1200 && pEm->Id < PLD_COUNT)
            {
                if (no == STEP_WALK)
                {
                    padVibFadeSet(1, 130, 100, 0);
                    padVibFadeSet(9, 85, 10, 1);
                }
                if (no == STEP_RUN)
                {
                    padVibFadeSet(3, 50, 100, 0);
                    padVibFadeSet(5, 85, 10, 3);
                }
            }
            if (no == STEP_WALK)
            {
                stsvec.vx = 200;
                EspCallMacro(0x1A, 0, 0, 0xE00, GDIR, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                EspCallMacro(0x1A, 0, 0, 0xC00, GDIR + ANGLE_90, &pParts->Workm, &stsvec);
                EspCallMacro(0x1A, 0, 0, 0xC00, GDIR + ANGLE_270, &pParts->Workm, &stsvec);
            }
            if (no == STEP_RUN)
            {
                stsvec.vx = 600;
                EspCallMacro(0x1A, 0, 0, 0x1600, GDIR, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                EspCallMacro(0x1A, 0, 0, 0x1100, GDIR + ANGLE_90, &pParts->Workm, &stsvec);
                EspCallMacro(0x1A, 0, 0, 0x1100, GDIR + ANGLE_270, &pParts->Workm, &stsvec);
            }
        }
    }
    floor_mask = kutu & 0x7F;
    if (pEm->pOn_om)
    {
        no = 6;
    }
    else
    {
        no += floor_mask;
    }
    pSseff += no;
    if (*(LONG*)pSseff == -1 || Vid == -1) return;
    Pri = pSseff->tone_pri & 0xF;
    Pri--;
    // a step refused on its own channel goes to channel 23
    if (checkSePriority(Sch, Pri & 0xFF))
    {
        Sch = 0x17;
    }
    Pno = pSseff->pan_prog & 0x7F;
    Tno = pSseff->tone_pri >> 4;
    // GNU statement expression keeps Pno << 9 ahead of Tno << 5
    pVag = (VagAtr*)(pVh + ((Pno << 9) + ({ (Tno << 5) + 0x820; })));
    if (Reverb_flg)
    {
        pVag->mode |= Reverb_flg;
    }
    else
    {
        pVag->mode &= ~4;
    }
    Se_pri[Sch].Pri = Pri & 7;
    Se_pri[Sch].Vch = Sch;
    pReq = &Entory[Sch];
    pReq->SENo = no;
    pReq->Be_flg = 1;
    pReq->Vid = Vid;
    pReq->Pno = Pno;
    pReq->Tno = Tno;
    pReq->Not = pVag->min + randByte() % 2;
    pReq->Fin = pVag->shift;
    pReq->Vol = pVag->vol;
    pReq->Vor = pVag->vol;
    pReq->Pos_x = pEm->Pos_x;
    pReq->Pos_y = pEm->Pos_y;
    pReq->Pos_z = pEm->Pos_z;
    pReq->flg_3D = SE_3D;
}
