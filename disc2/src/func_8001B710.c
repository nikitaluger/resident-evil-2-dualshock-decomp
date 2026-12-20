typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
#define VOID void
typedef void (*CODE_PTR)();
#define EMD_10 0x10
#define EMD_1F 0x1F
#define PLD_COUNT 0x10
#define CDEMD0_EMS 470
#define CD_READ_PRE_TASK 3
#define EM_OV_LOAD_BASE ((UCHAR (*)[0xD000])0x80100000)
#define DiscLBA0(f) (((f).sec_high << 16) + (f).sector)
typedef struct EM_BIN_INFO { USHORT Id; USHORT Use; } EM_BIN_INFO;
typedef struct GLOBAL
{
    UCHAR pad[0x3CB4];
    CODE_PTR Em_move_tbl[96];
    CODE_PTR Em_ov_mtbl[2][96];
    EM_BIN_INFO Em_bin_info[2];
} GLOBAL;
typedef struct fpos
{
    ULONG size;
    USHORT sector;
    UCHAR sec_high;
    UCHAR sum;
} fpos;
typedef struct DATA_POS { ULONG Offset; ULONG Size; } DATA_POS;
typedef struct CD
{
    UCHAR pad0[0x8];
    ULONG Fsize;
    ULONG pad1[2];
    ULONG Fsector;
    USHORT pad2[2];
    USHORT Fno;
    UCHAR Fsum;
} CD;
extern GLOBAL D_800CC1A0;
#define G D_800CC1A0
extern CD D_800D52B8;
#define Cd D_800D52B8
extern fpos D_8009885C[];
#define floc D_8009885C
extern DATA_POS D_8009B83C[];
#define cdemd0_pos D_8009B83C
extern UCHAR D_8009C19C[];
#define cdemd0_sum D_8009C19C
extern UCHAR D_800108C4[];
ULONG func_80012FB8(ULONG, ULONG*, ULONG, UCHAR*);
/**
 * Makes an enemy overlay resident: picks one of the two overlay banks for the given enemy id (marking
 * its file-table entry in use), points the enemy move table at the loaded code, and CD-reads the
 * overlay from the disc file table.
 */
VOID func_8001B710(ULONG Id)
{
    LONG i;         // chosen bank; -1 or 2 when both are in use
    ULONG Em_id;    // Id with 0x10-0x1F folded to 0x10
    ULONG nEm;      // file table entry of the overlay
    GLOBAL* pG = &G;

    if (G.Em_ov_mtbl[0][Id - PLD_COUNT] == NULL)
        return;

    Em_id = Id;
    if (Id >= EMD_10 && Id <= EMD_1F)
    {
        Em_id = EMD_10;
    }

    if (Em_id == EMD_10)
    {
        for (i = 1; i >= 0; i--)
        {
            if (pG->Em_bin_info[i].Id == Em_id)
            {
                pG->Em_bin_info[i].Use = 1;
                pG->Em_move_tbl[Id - PLD_COUNT] = pG->Em_ov_mtbl[i][Id - PLD_COUNT];
                return;
            }
        }

        if (pG->Em_bin_info[1].Use == 0)
        {
            i = 1;
        }
        else if (pG->Em_bin_info[0].Use == 0)
        {
            i = 0;
        }
        // else: i == -1
    }
    else
    {
        for (i = 0; i < 2; i++)
        {
            if (pG->Em_bin_info[i].Id == Em_id)
            {
                pG->Em_bin_info[i].Use = 1;
                return;
            }
        }

        if (pG->Em_bin_info[0].Use == 0)
        {
            i = 0;
        }
        else if (pG->Em_bin_info[1].Use == 0)
        {
            i = 1;
        }
        // else: i == 2
    }

    // file table entries of an Id (cdemd1_pos with DISC2, else cdemd0_pos): +0 bank 1 overlay,
    // +1 bank 0 overlay, +2 texture, +3 model
    pG->Em_bin_info[i].Use = 1;
    pG->Em_bin_info[i].Id = (USHORT)Em_id;
    pG->Em_move_tbl[Id - PLD_COUNT] = pG->Em_ov_mtbl[i][Id - PLD_COUNT];

    nEm = 1 - i + ((Em_id - PLD_COUNT) << 2);

#ifdef DISC2
    Cd.Fno = CDEMD1_EMS;
    Cd.Fsize = cdemd1_pos[nEm].Size;
    Cd.Fsector = cdemd1_pos[nEm].Offset;
    floc[CDEMD1_EMS].sum = cdemd1_sum[nEm];
    Cd.Fsum = cdemd1_sum[nEm];
    Cd.Fsector += DiscLBA0(floc[CDEMD1_EMS]);

    func_80012FB8(CDEMD1_EMS, (ULONG*)EM_OV_LOAD_BASE[i], CD_READ_PRE_TASK, (UCHAR*)"EMS");
#else
    Cd.Fno = CDEMD0_EMS;
    Cd.Fsize = cdemd0_pos[nEm].Size;
    Cd.Fsector = cdemd0_pos[nEm].Offset;
    floc[CDEMD0_EMS].sum = cdemd0_sum[nEm];
    Cd.Fsum = cdemd0_sum[nEm];
    Cd.Fsector += DiscLBA0(floc[CDEMD0_EMS]);

    func_80012FB8(CDEMD0_EMS, (ULONG*)EM_OV_LOAD_BASE[i], CD_READ_PRE_TASK, (UCHAR*)"EMS");
#endif
}
