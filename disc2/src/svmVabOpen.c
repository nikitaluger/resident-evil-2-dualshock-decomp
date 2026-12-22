typedef unsigned long u_long; typedef unsigned short u_short; typedef unsigned char u_char;
typedef struct { u_char tones; u_char mvol; u_char prior; u_char mode; u_char mpan; char reserved0; short attr; unsigned int reserved1; unsigned int reserved2; } ProgAtr;
typedef struct { int form; int ver; int id; unsigned int fsize; u_short reserved0; u_short ps; u_short ts; u_short vs; u_char mvol; u_char pan; u_char attr1; u_char attr2; unsigned int reserved1; } VabHdr;
typedef struct { u_char prior; u_char mode; u_char vol; u_char pan; u_char center; u_char shift; u_char min; u_char max; u_char vibW; u_char vibT; u_char porW; u_char porT; u_char pbmin; u_char pbmax; u_char reserved1; u_char reserved2; u_short adsr1; u_short adsr2; short prog; short vag; short reserved[4]; } VagAtr;
#define NUM_VAB 16
#define LEN(x) ((s32)(sizeof(x) / sizeof(*(x))))
extern u8 gVabLoadState[16];
extern u16 gLoadedVabCount;
extern VabHdr *gVabHeaderTable[16];
extern ProgAtr *gSvmVabProgramAttrs[16];
extern VagAtr *gVabToneTable[16];
extern unsigned gVabSpuAddr[16];
extern s32 gVabSize[16];
extern short g_svmMaxPrograms;
extern s32 spuSetTransferBusy(s32);
extern s32 spuIsTransferCompleted(void);
extern s32 spuMalloc(s32);
#define _svm_vab_used gVabLoadState
#define _svm_vab_count gLoadedVabCount
#define _svm_vab_vh gVabHeaderTable
#define _svm_vab_pg gSvmVabProgramAttrs
#define _svm_vab_tn gVabToneTable
#define _svm_vab_start gVabSpuAddr
#define _svm_vab_total gVabSize
#define kMaxPrograms g_svmMaxPrograms
#define _spu_setInTransfer spuSetTransferBusy
#define _spu_getInTransfer spuIsTransferCompleted
#define SpuMalloc spuMalloc
/** Loads a VAB sound bank into the SPU: validates the bank header, registers a
 *  VAB slot, walks the program and tone tables, allocates SPU memory for the
 *  wave data and patches each program's tone pointers. Returns the VAB slot
 *  id, or -1 if the bank is invalid or there is not enough SPU memory. */
s16 svmVabOpen(u_char* vabData, short requestedId, short allocMode, u_long spuAddr) {
    int vagLens[256];
    int i;
    int size;
    short vabId;
    unsigned short vagHeaderLen;
    unsigned short* vagOffsetTable;
    unsigned int magic;
    unsigned spuBase;
    unsigned char numVags;
    unsigned char* ptr;
    ProgAtr* progTable;
    VabHdr* vabHeader;

    vabId = NUM_VAB;
#ifndef __psyz
    // TODO this locks on Psy-Z
    if (_spu_getInTransfer() == 1) {
        return -1;
    }
#endif
    _spu_setInTransfer(1);
    if (requestedId >= NUM_VAB) {
        _spu_setInTransfer(0);
        return -1;
    }
    if (requestedId == -1) {
        for (i = 0; i < NUM_VAB; i++) {
            if (_svm_vab_used[i] == 0) {
                _svm_vab_used[i] = 1;
                vabId = i;
                _svm_vab_count++;
                break;
            }
        }
    } else {
        ptr = _svm_vab_used;
        if (ptr[requestedId] == 0) {
            _svm_vab_used[requestedId] = 1;
            vabId = requestedId;
            _svm_vab_count++;
        }
    }
    if (vabId >= 0x10) {
        _spu_setInTransfer(0);
        return -1;
    }

    ptr = vabData;
    _svm_vab_vh[vabId] = (VabHdr*)ptr;
    ptr += sizeof(VabHdr);
    vabHeader = (VabHdr*)vabData;
    magic = vabHeader->form;
    if ((magic >> 8) != ('V' << 0x10 | 'A' << 0x8 | 'B')) {
        _svm_vab_used[vabId] = 0;
        _spu_setInTransfer(0);
        _svm_vab_count--;
        return -1;
    }
    if ((magic & 0xFF) == 'p') {
        if (vabHeader->ver >= 5) {
            kMaxPrograms = 0x80;
        } else {
            kMaxPrograms = 0x40;
        }
    } else {
        kMaxPrograms = 0x40;
    }
    if (vabHeader->ps > kMaxPrograms) {
        _svm_vab_used[vabId] = 0;
        _spu_setInTransfer(0);
        _svm_vab_count--;
        return -1;
    }

    _svm_vab_pg[vabId] = (ProgAtr*)ptr;
    progTable = (ProgAtr*)ptr;
    ptr += kMaxPrograms * 0x10;
    size = 0;
    for (i = 0; i < kMaxPrograms; i++) {
        progTable[i].reserved1 = size;
        if (progTable[i].tones != 0) {
            size++;
        }
    }
    size = 0;
    _svm_vab_tn[vabId] = (VagAtr*)ptr;
    vagOffsetTable = (u16*)(ptr + vabHeader->ps * 512);
    numVags = vabHeader->vs;
    for (i = 0; i < LEN(vagLens); i++) {
        if (numVags >= i) {
            vagHeaderLen = *vagOffsetTable;
            if (vabHeader->ver >= 5) {
                vagLens[i] = vagHeaderLen * 8;
            } else {
                vagLens[i] = vagHeaderLen * 4;
            }
            size += vagLens[i];
        }
        vagOffsetTable++;
    }

    if (allocMode == 0) {
        spuBase = (unsigned)SpuMalloc(size);
        if (spuBase == -1) {
            _svm_vab_used[vabId] = 0;
            _spu_setInTransfer(0);
            _svm_vab_count--;
            return -1;
        }
    } else {
        spuBase = spuAddr;
    }
    if (spuBase + size > 0x80000) {
        _svm_vab_used[vabId] = 0;
        _spu_setInTransfer(0);
        _svm_vab_count--;
        return -1;
    }
    _svm_vab_start[vabId] = spuBase;
    size = 0;
    for (i = 0; i <= numVags; i++) {
        size += vagLens[i];
        if (!(i & 1)) {
            ((short*)&progTable[i / 2].reserved2)[0] = (spuBase + size) / 8;
        } else {
            ((short*)&progTable[i / 2].reserved2)[1] = (spuBase + size) / 8;
        }
    }

    _svm_vab_total[vabId] = size;
    _svm_vab_used[vabId] = 2;
    return vabId;
}
