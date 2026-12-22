/* identical to func_8005BD6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Queues an enemy sound effect. Resolves the SE entry from the enemy EDT bank, allocates a voice
 * channel by priority, applies reverb to the VAG tone attributes, and fills the sound request
 * record(s) with pitch, volume and the 3D position from the enemy work.
 */
VOID enemySeRequest(UCHAR SENo, ENEMY_WORK* pEm)
{
    register ULONG Pno;
    register ULONG Tno;
    register ULONG extra_cnt;
    register ULONG vch;
    register ULONG pri_lo;
    register LONG vab_type;
    register VagAtr* pVag;
    register EDT_TABLE_WORK* pEdt_ent;
    register ULONG ofs_a;
    register REQUEST* pRec;

    if (pEm->Be_flg & EM_BE_SND_RELATED)
    {
        SENo += 0x10;
    }
    pEdt_ent = pEdt_adr[SE_BANK_ENEMY];
    vab_type = ((SCHAR*)Vab_id)[SE_BANK_ENEMY];
    pEdt_ent += SENo;
    if (*(LONG*)pEdt_ent == -1 || vab_type == -1) return;
    if (pEdt_ent->id_check & 0x80)
    {
        vab_type = pEdt_ent->id_check & 0x7F;
    }
    pri_lo = pEdt_ent->tone_pri & 0xF;
    vch = pEdt_ent->monopoly & 0x1F;
    if (checkSePriority((UCHAR)vch, pri_lo)) return;
    pRec = (REQUEST*)pVh_tbl[SE_BANK_ENEMY];
    Pno = pEdt_ent->pan_prog & 0x7F;
    Tno = pEdt_ent->tone_pri >> 4;
    extra_cnt = pEdt_ent->monopoly >> 5;
    ofs_a = (Tno << 5) + 0x820;
    pVag = (VagAtr*)((UCHAR*)pRec + ((Pno << 9) + ofs_a));
    if (Reverb_flg)
    {
        pVag->mode |= Reverb_flg;
    }
    else
    {
        pVag->mode &= ~4;
    }
    Se_pri[vch].Pri = pri_lo & 7;
    Se_pri[vch].Vch = vch;
    pRec = &Entory[vch];
    pRec->SENo = SENo;
    pRec->Be_flg = 1;
    pRec->Vid = vab_type;
    pRec->Pno = Pno;
    pRec->Tno = Tno;
    pRec->Not = pVag->min;
    pRec->Fin = pVag->shift;
    pRec->Vol = pVag->vol;
    pRec->Vor = pVag->vol;
    pRec->Pos_x = pEm->Pos_x;
    pRec->Pos_y = pEm->Pos_y;
    pRec->Pos_z = pEm->Pos_z;
    pRec->flg_3D = SE_3D;
    while (extra_cnt)
    {
        extra_cnt--;
        vch++;
        Tno++;
        pRec = (REQUEST*)pVh_tbl[SE_BANK_ENEMY];
        ofs_a = (Tno << 5) + 0x820;
        pVag = (VagAtr*)((UCHAR*)pRec + ((Pno << 9) + ofs_a));
        if (Reverb_flg)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
        Se_pri[vch].Pri = pri_lo & 7;
        Se_pri[vch].Vch = vch;
        pRec = &Entory[vch];
        pRec->SENo = SENo;
        pRec->Be_flg = 1;
        pRec->Vid = vab_type;
        pRec->Pno = Pno;
        pRec->Tno = Tno;
        pRec->Not = pVag->min;
        pRec->Fin = pVag->shift;
        pRec->Vol = pVag->vol;
        pRec->Vor = pVag->vol;
        pRec->Pos_x = pEm->Pos_x;
        pRec->Pos_y = pEm->Pos_y;
        pRec->Pos_z = pEm->Pos_z;
        pRec->flg_3D = SE_3D;
    }
}
