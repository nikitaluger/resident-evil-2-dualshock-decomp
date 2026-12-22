/* identical to func_8005BA28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
#define VOID void
#define EM_BE_SND_RELATED (1UL << 13)
#define SE_BANK_ENEMY 3
#define SE_3D 1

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

typedef struct SEENTRY
{
    UCHAR Pri;
    UCHAR Vch;
} SEENTRY;

typedef struct REQUEST
{
    signed char Be_flg;
    signed char SENo;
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

typedef struct
{
    LONG Be_flg;
    char pad0[0x34];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
} ENEMY_WORK;

extern EDT_TABLE_WORK* gEdtTable[6];
extern SCHAR gVabId[16];
extern ULONG* gVabHeadTable[8];
extern UCHAR gReverbFlag;
extern SEENTRY gSeChannel[24];
extern REQUEST gSeRequest[24];
#define pEdt_adr gEdtTable
#define Vab_id gVabId
#define pVh_tbl gVabHeadTable
#define Reverb_flg gReverbFlag
#define Se_pri gSeChannel
#define Entory gSeRequest

UCHAR checkSePriority(UCHAR, UCHAR);

typedef struct { LONG vx, vy, vz, pad; } VECTOR;
#define SE_BANK_SFT 24
#define SE_NO_SFT 16
#define SE_BANK_DOOR 0
#define SE_BANK_ROOM 2
#define SE_BANK_CORE 4
#define SOUND_CORE_DRY_NO 4
#define Snd_se_pri_ck checkSePriority
/**
 * Queues a sound effect request from encoded bank/tone/3D bits and source position, resolving VAB/EDT
 * data, reverb mode, and priority before filling one or more SE entry slots.
 */
VOID soundEffect(ULONG bits, VECTOR* pVec)
{
    register ULONG bank;
    register ULONG SENo_b;
    register ULONG flg3d;
    register UCHAR Pno;
    register ULONG Tno;
    register ULONG extra_cnt;
    register ULONG vch;
    register ULONG pri_lo;
    register LONG vab_type;
    register ULONG vab_flg;
    register VagAtr* pVag;
    register UCHAR* pVh;
    register EDT_TABLE_WORK* pEdt_ent;
    register ULONG ofs_a;
    register REQUEST* pRec;

    bank = bits >> SE_BANK_SFT;
    if (((SCHAR*)Vab_id)[bank] == -1) return;
    vab_type = ((SCHAR*)Vab_id)[bank];
    SENo_b = (bits >> SE_NO_SFT) & 0xFF;
    flg3d = bits & 0xFF;
    pEdt_ent = pEdt_adr[bank];
    pEdt_ent += SENo_b;
    if (*(LONG*)pEdt_ent == -1) return;
    if (pEdt_ent->id_check & 0x80)
    {
        vab_type = pEdt_ent->id_check & 0x7F;
    }
    pVh = (UCHAR*)pVh_tbl[bank];
    vch = pEdt_ent->monopoly & 0x1F;
    Tno = pEdt_ent->tone_pri >> 4;
    extra_cnt = pEdt_ent->monopoly >> 5;
    Pno = pEdt_ent->pan_prog & 0x7F;
    pVag = (VagAtr*)(pVh + ((Pno << 9) + ({ (Tno << 5) + 0x820; })));
    pri_lo = pEdt_ent->tone_pri & 0xF;
    if (vab_type == SE_BANK_CORE && SENo_b >= SOUND_CORE_DRY_NO)
    {
        pVag->mode &= ~4;
    }
    else if (vab_type == SE_BANK_ROOM)
    {
        if ((pVag->mode & 4) && Reverb_flg)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
    }
    else
    {
        if (Reverb_flg && vab_type != SE_BANK_DOOR)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
    }
    vab_flg = pVag->mode;
    if (Snd_se_pri_ck((UCHAR)vch, pri_lo)) return;

    ofs_a = 1;
    Se_pri[vch].Pri = pri_lo & 7;
    Se_pri[vch].Vch = vch;
    pRec = &Entory[vch];
    do
    {
        pRec->SENo = SENo_b;
    } while (0);
    pRec->Be_flg = ofs_a;
    pRec->Vid = vab_type;
    do
    {
        pRec->Pno = Pno;
        pRec->Tno = Tno;
    } while (0);
    pRec->Not = pVag->min;
    pRec->Fin = pVag->shift;
    pRec->Vol = pVag->vol;
    pRec->Vor = pVag->vol;
    pRec->Pos_x = pVec->vx;
    pRec->Pos_y = pVec->vy;
    pRec->Pos_z = pVec->vz;
    pRec->flg_3D = flg3d;
    while (extra_cnt)
    {
        extra_cnt--;
        vch++;
        Tno++;
        pVh = (UCHAR*)pVh_tbl[bank];
        ofs_a = (Tno << 5) + 0x820;
        pVag = (VagAtr*)(pVh + ((Pno << 9) + ofs_a));
        pVag->mode = vab_flg;
        Se_pri[vch].Pri = pri_lo & 7;
        Se_pri[vch].Vch = vch;
        pRec = &Entory[vch];
        pRec->SENo = SENo_b;
        pRec->Be_flg = 1;
        pRec->Vid = vab_type;
        pRec->Pno = Pno;
        pRec->Tno = Tno;
        pRec->Not = pVag->min;
        pRec->Fin = pVag->shift;
        pRec->Vol = pVag->vol;
        pRec->Vor = pVag->vol;
        pRec->Pos_x = pVec->vx;
        pRec->Pos_y = pVec->vy;
        pRec->Pos_z = pVec->vz;
        pRec->flg_3D = flg3d;
    }
}
