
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
typedef void (*CODE_PTR)();

typedef struct EM_BIN_INFO
{
    USHORT Id;
    USHORT Use;
} EM_BIN_INFO;

typedef struct GLOBAL
{
    UCHAR pad0[0x3E34];
    CODE_PTR Em_ov_mtbl[2][96];
    EM_BIN_INFO Em_bin_info[2];
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
#define EM_OV_BANK_SIZE 0xD000
#define EM_ID38_ENTRY_OFS 0x018

extern UCHAR Em_ov_bank[];
#define force_ptr(off) ((CODE_PTR)force_ptr_from(Em_ov_bank, (off)))
/**
 * Initializes the enemy overlay dispatch table. For each of the two overlay banks it fills the
 * per-enemy-ID slots with entry points into the loaded enemy overlay image, so enemy code can be
 * called through the table. The two bin-info IDs are cleared to 0xFF at the start.
 */
VOID initEnemyOverlayTable(VOID)
{
    CODE_PTR p_em110;    // Em110, stored to slots 0x00-0x0F (one shared overlay)
    CODE_PTR p_em210;    // Em210, the same in bank 1
    CODE_PTR p_em12d;    // Em12d, stored to slot 0x1D
    CODE_PTR p_em22d;    // Em22d, the same in bank 1
    CODE_PTR p_em12e;    // Em12e, stored to slots 0x1E and 0x29 (Id 0x39 is a byte copy of EM2E)
    CODE_PTR p_em22e;    // Em22e, the same in bank 1

    G.Em_bin_info[0].Id = 0xFF; empty_barrier();
    G.Em_bin_info[1].Id = 0xFF; empty_barrier();
    p_em110 = force_ptr(0x2bcu);
    G.Em_ov_mtbl[0][0x00] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x01] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x02] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x03] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x04] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x05] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x06] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x07] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x08] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x09] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x0A] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x0B] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x0C] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x0D] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x0E] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x0F] = p_em110; empty_barrier();
    G.Em_ov_mtbl[0][0x10] = force_ptr(0x0u); empty_barrier();
    G.Em_ov_mtbl[0][0x11] = force_ptr(0x138u); empty_barrier();
    G.Em_ov_mtbl[0][0x12] = force_ptr(0x2eacu); empty_barrier();
    G.Em_ov_mtbl[0][0x13] = force_ptr(0x18cu); empty_barrier();
    G.Em_ov_mtbl[0][0x14] = force_ptr(0x2d7cu); empty_barrier();
    G.Em_ov_mtbl[0][0x15] = force_ptr(0xc4u); empty_barrier();
    G.Em_ov_mtbl[0][0x16] = force_ptr(0x18u); empty_barrier();
    G.Em_ov_mtbl[0][0x17] = force_ptr(0xdcu); empty_barrier();
    G.Em_ov_mtbl[0][0x18] = force_ptr(0xf8u); empty_barrier();
    G.Em_ov_mtbl[0][0x19] = force_ptr(0x74u); empty_barrier();
    G.Em_ov_mtbl[0][0x1A] = force_ptr(0x1190u); empty_barrier();
    G.Em_ov_mtbl[0][0x1B] = force_ptr(0x1878u); empty_barrier();
    G.Em_ov_mtbl[0][0x1C] = force_ptr(0x0u); empty_barrier();
    p_em12d = force_ptr(0x14u);
    p_em12e = force_ptr(0x0u);
    G.Em_ov_mtbl[0][0x1D] = p_em12d; empty_barrier();
    G.Em_ov_mtbl[0][0x1E] = p_em12e;
    G.Em_ov_mtbl[0][0x1F] = force_ptr(0x30u); empty_barrier();
    G.Em_ov_mtbl[0][0x20] = force_ptr(0x138u); empty_barrier();
    G.Em_ov_mtbl[0][0x21] = force_ptr(0xc8u); empty_barrier();
    G.Em_ov_mtbl[0][0x23] = force_ptr(0x94u); empty_barrier();
    G.Em_ov_mtbl[0][0x24] = force_ptr(0x130u); empty_barrier();
    G.Em_ov_mtbl[0][0x26] = force_ptr(0xb8u); empty_barrier();
    G.Em_ov_mtbl[0][0x27] = force_ptr(0x174u); empty_barrier();
    G.Em_ov_mtbl[0][0x28] = force_ptr(0x14u); empty_barrier();
    G.Em_ov_mtbl[0][0x2A] = force_ptr(0x2cu); empty_barrier();
    G.Em_ov_mtbl[0][0x2B] = force_ptr(0x0u); empty_barrier();
    G.Em_ov_mtbl[0][0x2E] = force_ptr(0x0u); empty_barrier();
    G.Em_ov_mtbl[0][0x2F] = force_ptr(0x0u); empty_barrier();
    p_em210 = force_ptr(0xd2bcu);
    G.Em_ov_mtbl[1][0x00] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x01] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x02] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x03] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x04] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x05] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x06] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x07] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x08] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x09] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x0A] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x0B] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x0C] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x0D] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x0E] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x0F] = p_em210; empty_barrier();
    G.Em_ov_mtbl[1][0x10] = force_ptr(0xd000u); empty_barrier();
    G.Em_ov_mtbl[1][0x11] = force_ptr(0xd138u); empty_barrier();
    G.Em_ov_mtbl[1][0x12] = force_ptr(0xfeacu); empty_barrier();
    G.Em_ov_mtbl[1][0x13] = force_ptr(0xd18cu); empty_barrier();
    G.Em_ov_mtbl[1][0x14] = force_ptr(0xfd7cu); empty_barrier();
    G.Em_ov_mtbl[0][0x29] = p_em12e;
    G.Em_ov_mtbl[1][0x15] = force_ptr(0xd0c4u); empty_barrier();
    G.Em_ov_mtbl[1][0x16] = force_ptr(0xd018u); empty_barrier();
    G.Em_ov_mtbl[1][0x17] = force_ptr(0xd0dcu); empty_barrier();
    G.Em_ov_mtbl[1][0x18] = force_ptr(0xd0f8u); empty_barrier();
    G.Em_ov_mtbl[1][0x19] = force_ptr(0xd074u); empty_barrier();
    G.Em_ov_mtbl[1][0x1A] = force_ptr(0xe190u); empty_barrier();
    G.Em_ov_mtbl[1][0x1B] = force_ptr(0xe878u); empty_barrier();
    G.Em_ov_mtbl[1][0x1C] = force_ptr(0xd000u); empty_barrier();
    p_em22d = force_ptr(0xd014u);
    p_em22e = force_ptr(0xd000u);
    G.Em_ov_mtbl[1][0x1D] = p_em22d; empty_barrier();
    G.Em_ov_mtbl[1][0x1F] = force_ptr(0xd030u); empty_barrier();
    G.Em_ov_mtbl[1][0x20] = force_ptr(0xd138u); empty_barrier();
    G.Em_ov_mtbl[1][0x21] = force_ptr(0xd0c8u); empty_barrier();
    G.Em_ov_mtbl[1][0x23] = force_ptr(0xd094u); empty_barrier();
    G.Em_ov_mtbl[1][0x24] = force_ptr(0xd130u); empty_barrier();
    G.Em_ov_mtbl[1][0x26] = force_ptr(0xd0b8u); empty_barrier();
    G.Em_ov_mtbl[1][0x27] = force_ptr(0xd174u); empty_barrier();
    G.Em_ov_mtbl[1][0x28] = force_ptr(0xd014u); empty_barrier();
    G.Em_ov_mtbl[1][0x2A] = force_ptr(0xd02cu); empty_barrier();
    G.Em_ov_mtbl[1][0x2B] = force_ptr(0xd000u); empty_barrier();
    G.Em_ov_mtbl[1][0x2E] = force_ptr(0xd000u); empty_barrier();
    G.Em_ov_mtbl[1][0x1E] = p_em22e;
    G.Em_ov_mtbl[1][0x29] = p_em22e;
    G.Em_ov_mtbl[1][0x2F] = force_ptr(0xd000u); empty_barrier();
}
