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
extern GLOBAL gGpuWork;
#define G gGpuWork
extern CD gCd;
#define Cd gCd
extern fpos gCdFileLocTable[];
#define floc gCdFileLocTable
extern DATA_POS cdFile1D6ChunkOffset[];
#define cdemd0_pos cdFile1D6ChunkOffset
extern UCHAR gCdEmd0Sum[];
#define cdemd0_sum gCdEmd0Sum
ULONG cdReadSectors(ULONG, ULONG*, ULONG, UCHAR*);
/**
 * Makes an enemy overlay resident: picks one of the two overlay banks for the given enemy id (marking
 * its file-table entry in use), points the enemy move table at the loaded code, and CD-reads the
 * overlay from the disc file table.
 */
VOID loadEnemyOverlay(ULONG enemyId)
{
    LONG bank;      // chosen bank; -1 or 2 when both are in use
    ULONG baseId;   // enemyId with 0x10-0x1F folded to 0x10
    ULONG fileIdx;  // file table entry of the overlay
    GLOBAL* pGame = &G;

    if (G.Em_ov_mtbl[0][enemyId - PLD_COUNT] == NULL)
        return;

    baseId = enemyId;
    if (enemyId >= EMD_10 && enemyId <= EMD_1F)
    {
        baseId = EMD_10;
    }

    if (baseId == EMD_10)
    {
        for (bank = 1; bank >= 0; bank--)
        {
            if (pGame->Em_bin_info[bank].Id == baseId)
            {
                pGame->Em_bin_info[bank].Use = 1;
                pGame->Em_move_tbl[enemyId - PLD_COUNT] = pGame->Em_ov_mtbl[bank][enemyId - PLD_COUNT];
                return;
            }
        }

        if (pGame->Em_bin_info[1].Use == 0)
        {
            bank = 1;
        }
        else if (pGame->Em_bin_info[0].Use == 0)
        {
            bank = 0;
        }
        // else: bank == -1
    }
    else
    {
        for (bank = 0; bank < 2; bank++)
        {
            if (pGame->Em_bin_info[bank].Id == baseId)
            {
                pGame->Em_bin_info[bank].Use = 1;
                return;
            }
        }

        if (pGame->Em_bin_info[0].Use == 0)
        {
            bank = 0;
        }
        else if (pGame->Em_bin_info[1].Use == 0)
        {
            bank = 1;
        }
        // else: bank == 2
    }

    // file table entries of an Id (cdemd1_pos with DISC2, else cdemd0_pos): +0 bank 1 overlay,
    // +1 bank 0 overlay, +2 texture, +3 model
    pGame->Em_bin_info[bank].Use = 1;
    pGame->Em_bin_info[bank].Id = (USHORT)baseId;
    pGame->Em_move_tbl[enemyId - PLD_COUNT] = pGame->Em_ov_mtbl[bank][enemyId - PLD_COUNT];

    fileIdx = 1 - bank + ((baseId - PLD_COUNT) << 2);

#ifdef DISC2
    Cd.Fno = CDEMD1_EMS;
    Cd.Fsize = cdemd1_pos[fileIdx].Size;
    Cd.Fsector = cdemd1_pos[fileIdx].Offset;
    floc[CDEMD1_EMS].sum = cdemd1_sum[fileIdx];
    Cd.Fsum = cdemd1_sum[fileIdx];
    Cd.Fsector += DiscLBA0(floc[CDEMD1_EMS]);

    cdReadSectors(CDEMD1_EMS, (ULONG*)EM_OV_LOAD_BASE[bank], CD_READ_PRE_TASK, (UCHAR*)"EMS");
#else
    Cd.Fno = CDEMD0_EMS;
    Cd.Fsize = cdemd0_pos[fileIdx].Size;
    Cd.Fsector = cdemd0_pos[fileIdx].Offset;
    floc[CDEMD0_EMS].sum = cdemd0_sum[fileIdx];
    Cd.Fsum = cdemd0_sum[fileIdx];
    Cd.Fsector += DiscLBA0(floc[CDEMD0_EMS]);

    cdReadSectors(CDEMD0_EMS, (ULONG*)EM_OV_LOAD_BASE[bank], CD_READ_PRE_TASK, (UCHAR*)"EMS");
#endif
}
