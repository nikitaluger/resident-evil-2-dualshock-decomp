typedef unsigned long u_long; typedef unsigned short u_short; typedef unsigned char u_char;
typedef struct { u_char tones; u_char mvol; u_char prior; u_char mode; u_char mpan; char reserved0; short attr; unsigned int reserved1; unsigned int reserved2; } ProgAtr;
typedef struct { int form; int ver; int id; unsigned int fsize; u_short reserved0; u_short ps; u_short ts; u_short vs; u_char mvol; u_char pan; u_char attr1; u_char attr2; unsigned int reserved1; } VabHdr;
typedef struct { u_char prior; u_char mode; u_char vol; u_char pan; u_char center; u_char shift; u_char min; u_char max; u_char vibW; u_char vibT; u_char porW; u_char porT; u_char pbmin; u_char pbmax; u_char reserved1; u_char reserved2; u_short adsr1; u_short adsr2; short prog; short vag; short reserved[4]; } VagAtr;
#define NUM_VAB 16
#define LEN(x) ((s32)(sizeof(x) / sizeof(*(x))))
extern u8 gSvVabUsed[16];
extern u16 gSvVabCount;
extern VabHdr *gSvVabHdrTable[16];
extern ProgAtr *gSvVabProgAtr[16];
extern VagAtr *gSvVagAtrTable[16];
extern unsigned gSvVabStartAddr[16];
extern s32 gSvVabTotalSize[16];
extern short gSvMaxPrograms;
extern s32 spuSetInTransfer(s32);
extern s32 spuGetInTransfer(void);
extern s32 SpuMalloc(s32);
#define _svm_vab_used gSvVabUsed
#define _svm_vab_count gSvVabCount
#define _svm_vab_vh gSvVabHdrTable
#define _svm_vab_pg gSvVabProgAtr
#define _svm_vab_tn gSvVagAtrTable
#define _svm_vab_start gSvVabStartAddr
#define _svm_vab_total gSvVabTotalSize
#define kMaxPrograms gSvMaxPrograms
#define _spu_setInTransfer spuSetInTransfer
#define _spu_getInTransfer spuGetInTransfer
#define SpuMalloc SpuMalloc
/**
 * Opens a VAB sound bank held in memory: validates the header, claims a VAB slot, allocates SPU RAM
 * (or uses the caller's address), and builds the program/tone tables with each program's SPU address.
 * Returns the VAB id, or -1 when the bank is invalid or does not fit.
 */
s16 svmVabOpen(u_char* addr, short vabid, short mode, u_long sbaddr) {
    int vagLens[256];
    int i;
    int size;
    short vab_id;
    unsigned short vag_header_len;
    unsigned short* ptr_vag_off_table;
    unsigned int magic;
    unsigned spuAllocMem;
    unsigned char num_vags;
    unsigned char* ptr;
    ProgAtr* progAtr;
    VabHdr* vab_header;

    vab_id = NUM_VAB;
#ifndef __psyz
    // TODO this locks on Psy-Z
    if (_spu_getInTransfer() == 1) {
        return -1;
    }
#endif
    _spu_setInTransfer(1);
    if (vabid >= NUM_VAB) {
        _spu_setInTransfer(0);
        return -1;
    }
    if (vabid == -1) {
        for (i = 0; i < NUM_VAB; i++) {
            if (_svm_vab_used[i] == 0) {
                _svm_vab_used[i] = 1;
                vab_id = i;
                _svm_vab_count++;
                break;
            }
        }
    } else {
        ptr = _svm_vab_used;
        if (ptr[vabid] == 0) {
            _svm_vab_used[vabid] = 1;
            vab_id = vabid;
            _svm_vab_count++;
        }
    }
    if (vab_id >= 0x10) {
        _spu_setInTransfer(0);
        return -1;
    }

    ptr = addr;
    _svm_vab_vh[vab_id] = (VabHdr*)ptr;
    ptr += sizeof(VabHdr);
    vab_header = (VabHdr*)addr;
    magic = vab_header->form;
    if ((magic >> 8) != ('V' << 0x10 | 'A' << 0x8 | 'B')) {
        _svm_vab_used[vab_id] = 0;
        _spu_setInTransfer(0);
        _svm_vab_count--;
        return -1;
    }
    if ((magic & 0xFF) == 'p') {
        if (vab_header->ver >= 5) {
            kMaxPrograms = 0x80;
        } else {
            kMaxPrograms = 0x40;
        }
    } else {
        kMaxPrograms = 0x40;
    }
    if (vab_header->ps > kMaxPrograms) {
        _svm_vab_used[vab_id] = 0;
        _spu_setInTransfer(0);
        _svm_vab_count--;
        return -1;
    }

    _svm_vab_pg[vab_id] = (ProgAtr*)ptr;
    progAtr = (ProgAtr*)ptr;
    ptr += kMaxPrograms * 0x10;
    size = 0;
    for (i = 0; i < kMaxPrograms; i++) {
        progAtr[i].reserved1 = size;
        if (progAtr[i].tones != 0) {
            size++;
        }
    }
    size = 0;
    _svm_vab_tn[vab_id] = (VagAtr*)ptr;
    ptr_vag_off_table = (u16*)(ptr + vab_header->ps * 512);
    num_vags = vab_header->vs;
    for (i = 0; i < LEN(vagLens); i++) {
        if (num_vags >= i) {
            vag_header_len = *ptr_vag_off_table;
            if (vab_header->ver >= 5) {
                vagLens[i] = vag_header_len * 8;
            } else {
                vagLens[i] = vag_header_len * 4;
            }
            size += vagLens[i];
        }
        ptr_vag_off_table++;
    }

    if (mode == 0) {
        spuAllocMem = (unsigned)SpuMalloc(size);
        if (spuAllocMem == -1) {
            _svm_vab_used[vab_id] = 0;
            _spu_setInTransfer(0);
            _svm_vab_count--;
            return -1;
        }
    } else {
        spuAllocMem = sbaddr;
    }
    if (spuAllocMem + size > 0x80000) {
        _svm_vab_used[vab_id] = 0;
        _spu_setInTransfer(0);
        _svm_vab_count--;
        return -1;
    }
    _svm_vab_start[vab_id] = spuAllocMem;
    size = 0;
    for (i = 0; i <= num_vags; i++) {
        size += vagLens[i];
        if (!(i & 1)) {
            ((short*)&progAtr[i / 2].reserved2)[0] = (spuAllocMem + size) / 8;
        } else {
            ((short*)&progAtr[i / 2].reserved2)[1] = (spuAllocMem + size) / 8;
        }
    }

    _svm_vab_total[vab_id] = size;
    _svm_vab_used[vab_id] = 2;
    return vab_id;
}
