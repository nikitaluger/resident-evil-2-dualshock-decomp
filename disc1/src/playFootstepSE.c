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

extern EDT_TABLE_WORK* pEdt_adr[6];
extern SCHAR Vab_id[16];
extern ULONG* pVh_tbl[8];
extern UCHAR Reverb_flg;
extern SEENTRY gSePriorityTable[24];
extern REQUEST gSpuVoiceTable[24];
typedef struct { UCHAR pad[0x3A86]; SHORT Cdir_y; } GLOBAL_TAIL;
extern GLOBAL_TAIL gGame;
#define GDIR (gGame.Cdir_y)

#define pEdt_adr pEdt_adr
#define Vab_id Vab_id
#define pVh_tbl pVh_tbl
#define Reverb_flg Reverb_flg
#define Se_pri gSePriorityTable
#define Entory gSpuVoiceTable

#define EspCallMacro(id, move, clut, mag, dir_y, pmat, svec) espCall((((ULONG)(id)) << 24) | (((ULONG)(((clut) << 3) + (move))) << 16) | (ULONG)(mag), dir_y, pmat, svec)

INT getFloorSoundBase(LONG, LONG, ULONG);
void padVibFadeSet(LONG, LONG, LONG, LONG);
UCHAR espCall(ULONG, LONG, MATRIX*, SVECTOR*);
UCHAR sndSePriorityCheck(UCHAR, UCHAR);
INT Rnd(VOID);

/**
 * Plays the footstep sound effect for a player or enemy step, including water splash effects and pad vibration when stepping in water.
 * Selects the sound bank/EDT entry from the actor and floor, then fills the SE request for the chosen channel.
 */
VOID playFootstepSE(INT stepNo, INT foot, ENEMY_WORK* actor)
{
    USHORT stepIndex = stepNo;       /* step number, narrowed from stepNo */
    USHORT footSide = foot;          /* foot, narrowed from foot */
    register USHORT footSoundBase;   /* base EDT entry: getFloorSoundBase result, SOUND_CORE_WALK_NO for Id 0x0D, 0x1A in water */
    register ULONG progNo;           /* program number from the EDT entry */
    register ULONG toneNo;           /* tone number from the EDT entry */
    register ULONG seChannel;        /* SE channel of this step */
    register ULONG priority;         /* EDT priority nibble */
    register LONG vabId;             /* VAB id of the footstep bank */
    SVECTOR splashVec;               /* splash effect offset from the foot part */
    register UCHAR* vabHeader;       /* VAB header of the footstep bank */
    register VagAtr* vagAttr;        /* tone attribute of the SE in the VAB header */
    register EDT_TABLE_WORK* seEntry; /* EDT table of the footstep bank, then the selected entry */
    register REQUEST* request;       /* request record being filled */
    register PARTS_W* parts;         /* part 1 of the work, splash origin for either foot */
    USHORT floorMask;                /* footSoundBase & 0x7F, added to stepIndex to pick the EDT entry (entry 6 while pOn_om is set) */

    if (actor->Id == PLD_0D)
    {
        seChannel = (footSide != PARTS_FOOT_R);
        seEntry = pEdt_adr[SE_BANK_CORE];
        vabId = ((SCHAR*)Vab_id)[SE_BANK_CORE];
        footSoundBase = SOUND_CORE_WALK_NO;
        vabHeader = (UCHAR*)pVh_tbl[SE_BANK_CORE];
    }
    else
    {
        footSoundBase = getFloorSoundBase(actor->Pos_x, actor->Pos_z, actor->nFloor);
        seEntry = pEdt_adr[SE_BANK_ROOM];
        vabId = ((SCHAR*)Vab_id)[SE_BANK_ROOM];
        vabHeader = (UCHAR*)pVh_tbl[SE_BANK_ROOM];
        if (actor->Id >= PLD_COUNT)
        {
            seChannel = (footSide == PARTS_FOOT_R) ? 2 : 3;
        }
        else
        {
            seChannel = (footSide != PARTS_FOOT_R);
        }
    }
    // in water: room bank, pad vibration and splash effects, whose direction always comes from GDIR
    if (actor->Water)
    {
        footSoundBase = 0x1A;
        parts = actor->pSin_parts_ptr;
        seEntry = pEdt_adr[SE_BANK_ROOM];
        vabId = ((SCHAR*)Vab_id)[SE_BANK_ROOM];
        parts++;
        vabHeader = (UCHAR*)pVh_tbl[SE_BANK_ROOM];
        splashVec.vy = actor->Water - parts->Workm.t[1];
        if (footSide == PARTS_FOOT_R)
        {
            splashVec.vz = -160;
        }
        else
        {
            splashVec.vz = 160;
        }
        if (actor->Id == PLD_0F)
        {
            if (splashVec.vy < 500)
            {
                vagAttr = (VagAtr*)STEP_RUN;    // keeps STEP_RUN in the register vagAttr gets later
                if (stepIndex == STEP_WALK)
                {
                    padVibFadeSet(1, 130, 100, 0);
                    padVibFadeSet(9, 85, 10, 1);
                }
                if (stepIndex == (ULONG)vagAttr)
                {
                    padVibFadeSet(3, 50, 100, 0);
                    padVibFadeSet(5, 85, 0, 3);
                }
            }
            splashVec.vy += 100;
            if (stepIndex == STEP_WALK)
            {
                splashVec.vx = 100;
                EspCallMacro(0x1A, 0, 0, 0xE00, GDIR, &parts->Workm, &splashVec);
                splashVec.vx = 0;
                EspCallMacro(0x1A, 0, 0, 0xC00, GDIR + ANGLE_90, &parts->Workm, &splashVec);
                EspCallMacro(0x1A, 0, 0, 0xC00, GDIR + ANGLE_270, &parts->Workm, &splashVec);
            }
            if (stepIndex == STEP_RUN)
            {
                splashVec.vx = 300;
                EspCallMacro(0x1A, 0, 0, 0x1200, GDIR, &parts->Workm, &splashVec);
                splashVec.vx = 0;
                EspCallMacro(0x1A, 0, 0, 0xE00, GDIR + ANGLE_90, &parts->Workm, &splashVec);
                EspCallMacro(0x1A, 0, 0, 0xE00, GDIR + ANGLE_270, &parts->Workm, &splashVec);
            }
        }
        else
        {
            if (splashVec.vy < 1200 && actor->Id < PLD_COUNT)
            {
                if (stepIndex == STEP_WALK)
                {
                    padVibFadeSet(1, 130, 100, 0);
                    padVibFadeSet(9, 85, 10, 1);
                }
                if (stepIndex == STEP_RUN)
                {
                    padVibFadeSet(3, 50, 100, 0);
                    padVibFadeSet(5, 85, 10, 3);
                }
            }
            if (stepIndex == STEP_WALK)
            {
                splashVec.vx = 200;
                EspCallMacro(0x1A, 0, 0, 0xE00, GDIR, &parts->Workm, &splashVec);
                splashVec.vx = 0;
                EspCallMacro(0x1A, 0, 0, 0xC00, GDIR + ANGLE_90, &parts->Workm, &splashVec);
                EspCallMacro(0x1A, 0, 0, 0xC00, GDIR + ANGLE_270, &parts->Workm, &splashVec);
            }
            if (stepIndex == STEP_RUN)
            {
                splashVec.vx = 600;
                EspCallMacro(0x1A, 0, 0, 0x1600, GDIR, &parts->Workm, &splashVec);
                splashVec.vx = 0;
                EspCallMacro(0x1A, 0, 0, 0x1100, GDIR + ANGLE_90, &parts->Workm, &splashVec);
                EspCallMacro(0x1A, 0, 0, 0x1100, GDIR + ANGLE_270, &parts->Workm, &splashVec);
            }
        }
    }
    floorMask = footSoundBase & 0x7F;
    if (actor->pOn_om)
    {
        stepIndex = 6;
    }
    else
    {
        stepIndex += floorMask;
    }
    seEntry += stepIndex;
    if (*(LONG*)seEntry == -1 || vabId == -1) return;
    priority = seEntry->tone_pri & 0xF;
    priority--;
    // a step refused on its own channel goes to channel 23
    if (sndSePriorityCheck(seChannel, priority & 0xFF))
    {
        seChannel = 0x17;
    }
    progNo = seEntry->pan_prog & 0x7F;
    toneNo = seEntry->tone_pri >> 4;
    // GNU statement expression keeps progNo << 9 ahead of toneNo << 5
    vagAttr = (VagAtr*)(vabHeader + ((progNo << 9) + ({ (toneNo << 5) + 0x820; })));
    if (Reverb_flg)
    {
        vagAttr->mode |= Reverb_flg;
    }
    else
    {
        vagAttr->mode &= ~4;
    }
    Se_pri[seChannel].Pri = priority & 7;
    Se_pri[seChannel].Vch = seChannel;
    request = &Entory[seChannel];
    request->SENo = stepIndex;
    request->Be_flg = 1;
    request->Vid = vabId;
    request->Pno = progNo;
    request->Tno = toneNo;
    request->Not = vagAttr->min + Rnd() % 2;
    request->Fin = vagAttr->shift;
    request->Vol = vagAttr->vol;
    request->Vor = vagAttr->vol;
    request->Pos_x = actor->Pos_x;
    request->Pos_y = actor->Pos_y;
    request->Pos_z = actor->Pos_z;
    request->flg_3D = SE_3D;
}
