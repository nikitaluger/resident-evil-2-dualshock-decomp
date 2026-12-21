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

extern EDT_TABLE_WORK* pEdt_adr[6];
extern SCHAR Vab_id[16];
extern ULONG* pVh_tbl[8];
extern UCHAR Reverb_flg;
extern SEENTRY gSePriorityTable[24];
extern REQUEST gSpuVoiceTable[24];
#define pEdt_adr pEdt_adr
#define Vab_id Vab_id
#define pVh_tbl pVh_tbl
#define Reverb_flg Reverb_flg
#define Se_pri gSePriorityTable
#define Entory gSpuVoiceTable

UCHAR sndSePriorityCheck(UCHAR, UCHAR);

/**
 * Queues a 3D enemy sound effect request from the enemy sound EDT entry and VAG attributes. Copies
 * voice/program/tone/position data into the SE request slots, handling optional extra voices.
 */
VOID requestEnemySoundEffect(UCHAR SENo, ENEMY_WORK* pEm)
{
    register ULONG Pno;
    register ULONG Tno;
    register ULONG extraCount;
    register ULONG vch;
    register ULONG priority;
    register LONG vab_type;
    register VagAtr* pVag;
    register EDT_TABLE_WORK* edtEntry;
    register ULONG ofs_a;
    register REQUEST* request;

    if (pEm->Be_flg & EM_BE_SND_RELATED)
    {
        SENo += 0x10;
    }
    edtEntry = pEdt_adr[SE_BANK_ENEMY];
    vab_type = ((SCHAR*)Vab_id)[SE_BANK_ENEMY];
    edtEntry += SENo;
    if (*(LONG*)edtEntry == -1 || vab_type == -1) return;
    if (edtEntry->id_check & 0x80)
    {
        vab_type = edtEntry->id_check & 0x7F;
    }
    priority = edtEntry->tone_pri & 0xF;
    vch = edtEntry->monopoly & 0x1F;
    if (sndSePriorityCheck((UCHAR)vch, priority)) return;
    request = (REQUEST*)pVh_tbl[SE_BANK_ENEMY];
    Pno = edtEntry->pan_prog & 0x7F;
    Tno = edtEntry->tone_pri >> 4;
    extraCount = edtEntry->monopoly >> 5;
    ofs_a = (Tno << 5) + 0x820;
    pVag = (VagAtr*)((UCHAR*)request + ((Pno << 9) + ofs_a));
    if (Reverb_flg)
    {
        pVag->mode |= Reverb_flg;
    }
    else
    {
        pVag->mode &= ~4;
    }
    Se_pri[vch].Pri = priority & 7;
    Se_pri[vch].Vch = vch;
    request = &Entory[vch];
    request->SENo = SENo;
    request->Be_flg = 1;
    request->Vid = vab_type;
    request->Pno = Pno;
    request->Tno = Tno;
    request->Not = pVag->min;
    request->Fin = pVag->shift;
    request->Vol = pVag->vol;
    request->Vor = pVag->vol;
    request->Pos_x = pEm->Pos_x;
    request->Pos_y = pEm->Pos_y;
    request->Pos_z = pEm->Pos_z;
    request->flg_3D = SE_3D;
    while (extraCount)
    {
        extraCount--;
        vch++;
        Tno++;
        request = (REQUEST*)pVh_tbl[SE_BANK_ENEMY];
        ofs_a = (Tno << 5) + 0x820;
        pVag = (VagAtr*)((UCHAR*)request + ((Pno << 9) + ofs_a));
        if (Reverb_flg)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
        Se_pri[vch].Pri = priority & 7;
        Se_pri[vch].Vch = vch;
        request = &Entory[vch];
        request->SENo = SENo;
        request->Be_flg = 1;
        request->Vid = vab_type;
        request->Pno = Pno;
        request->Tno = Tno;
        request->Not = pVag->min;
        request->Fin = pVag->shift;
        request->Vol = pVag->vol;
        request->Vor = pVag->vol;
        request->Pos_x = pEm->Pos_x;
        request->Pos_y = pEm->Pos_y;
        request->Pos_z = pEm->Pos_z;
        request->flg_3D = SE_3D;
    }
}
