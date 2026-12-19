/* identical to spuSetReverbModeParam in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned long u_long; typedef unsigned int size_t;
typedef struct { short left; short right; } SpuVolume;
typedef struct SpuReverbAttr { u_long mask; int mode; SpuVolume depth; int delay; int feedback; } SpuReverbAttr;
struct rev_param_entry { u32 flags; u16 dAPF1; u16 dAPF2; u16 vIIR; u16 vCOMB1; u16 vCOMB2; u16 vCOMB3; u16 vCOMB4; u16 vWALL; u16 vAPF1; u16 vAPF2; u16 mLSAME; u16 mRSAME; u16 mLCOMB1; u16 mRCOMB1; u16 mLCOMB2; u16 mRCOMB2; u16 dLSAME; u16 dRSAME; u16 mLDIFF; u16 mRDIFF; u16 mLCOMB3; u16 mRCOMB3; u16 mLCOMB4; u16 mRCOMB4; u16 dLDIFF; u16 dRDIFF; u16 mLAPF1; u16 mRAPF1; u16 mLAPF2; u16 mRAPF2; u16 vLIN; u16 vRIN; };
typedef struct { u8 pad0[0x180]; SpuVolume main_vol; SpuVolume rev_vol; u8 pad1[0x22]; u16 spucnt; } SPU_RXX;
extern volatile SPU_RXX *D_800AB1D8;
extern s32 D_800AB250;
extern s32 D_800AB6B4[];
extern struct rev_param_entry D_800AB704[];
extern SpuReverbAttr D_800AB254;
extern s32 func_800793C4(unsigned);
extern void func_80080BB4(struct rev_param_entry *);
extern s32 func_8007847C(s32);
extern s32 func_80078F64(s32, u32, s32);
#define SPUR(field) (D_800AB1D8->field)
#define SPUW(field, val) D_800AB1D8->field = (val)
#define SPU_REV_MODE (1 << 0)
#define SPU_REV_DEPTHL (1 << 1)
#define SPU_REV_DEPTHR (1 << 2)
#define SPU_REV_DELAYTIME (1 << 3)
#define SPU_REV_FEEDBACK (1 << 4)
#define SPU_REV_MODE_OFF 0
#define SPU_REV_MODE_ROOM 1
#define SPU_REV_MODE_STUDIO_A 2
#define SPU_REV_MODE_STUDIO_B 3
#define SPU_REV_MODE_STUDIO_C 4
#define SPU_REV_MODE_HALL 5
#define SPU_REV_MODE_SPACE 6
#define SPU_REV_MODE_ECHO 7
#define SPU_REV_MODE_DELAY 8
#define SPU_REV_MODE_PIPE 9
#define SPU_REV_MODE_MAX 10
#define SPU_REV_MODE_CLEAR_WA 0x100
#define SPU_RXX_REV_WA_START_ADDR 0xD1
#define SPU_REV_ATTR_DAPF1 (1u << 0)
#define SPU_REV_ATTR_DAPF2 (1u << 1)
#define SPU_REV_ATTR_VIIR (1u << 2)
#define SPU_REV_ATTR_VCOMB1 (1u << 3)
#define SPU_REV_ATTR_VCOMB2 (1u << 4)
#define SPU_REV_ATTR_VCOMB3 (1u << 5)
#define SPU_REV_ATTR_VCOMB4 (1u << 6)
#define SPU_REV_ATTR_VWALL (1u << 7)
#define SPU_REV_ATTR_VAPF1 (1u << 8)
#define SPU_REV_ATTR_VAPF2 (1u << 9)
#define SPU_REV_ATTR_MLSAME (1u << 10)
#define SPU_REV_ATTR_MRSAME (1u << 11)
#define SPU_REV_ATTR_MLCOMB1 (1u << 12)
#define SPU_REV_ATTR_MRCOMB1 (1u << 13)
#define SPU_REV_ATTR_MLCOMB2 (1u << 14)
#define SPU_REV_ATTR_MRCOMB2 (1u << 15)
#define SPU_REV_ATTR_DLSAME (1u << 16)
#define SPU_REV_ATTR_DRSAME (1u << 17)
#define SPU_REV_ATTR_MLDIFF (1u << 18)
#define SPU_REV_ATTR_MRDIFF (1u << 19)
#define SPU_REV_ATTR_MLCOMB3 (1u << 20)
#define SPU_REV_ATTR_MRCOMB3 (1u << 21)
#define SPU_REV_ATTR_MLCOMB4 (1u << 22)
#define SPU_REV_ATTR_MRCOMB4 (1u << 23)
#define SPU_REV_ATTR_DLDIFF (1u << 24)
#define SPU_REV_ATTR_DRDIFF (1u << 25)
#define SPU_REV_ATTR_MLAPF1 (1u << 26)
#define SPU_REV_ATTR_MRAPF1 (1u << 27)
#define SPU_REV_ATTR_MLAPF2 (1u << 28)
#define SPU_REV_ATTR_MRAPF2 (1u << 29)
#define SPU_REV_ATTR_VLIN (1u << 30)
#define SPU_REV_ATTR_VRIN (1u << 31)


static inline void copyReverbEntry(char* dst, char* src, size_t size) {
    while (size--) {
        *dst++ = *src++;
    }
}

/**
 * Psy-Q libspu SpuSetReverbModeParam: applies a SpuReverbAttr request (mask, mode, depth, delay,
 * feedback) to the SPU reverb registers. A mode change reloads the per-mode parameter table, reserves
 * the work area and writes its start address; delay and feedback updates recompute the derived
 * coefficients.
 */
s32 func_800806BC(SpuReverbAttr* attr) {
    struct rev_param_entry entry;
    u32 mode;
    u16 cnt;
    int wasEnabled = 0;
    int setMode = 0;
    int setDelay = 0;
    int clearWorkArea = 0;
    int setFeedback = 0;
    u32 mask = attr->mask;
    int setAll = attr->mask == 0;

    entry.flags = 0;
    if (setAll || mask & SPU_REV_MODE) {
        mode = attr->mode;
        if (attr->mode & SPU_REV_MODE_CLEAR_WA) {
            mode &= ~SPU_REV_MODE_CLEAR_WA;
            clearWorkArea = 1;
        }
        if (mode >= SPU_REV_MODE_MAX ||
            func_800793C4(D_800AB6B4[mode])) {
            return -1;
        }
        setMode = 1;
        D_800AB254.mode = mode;
        D_800AB250 = D_800AB6B4[D_800AB254.mode];
        copyReverbEntry(
            (char*)&entry, (char*)&D_800AB704[D_800AB254.mode],
            sizeof(struct rev_param_entry));
        switch (D_800AB254.mode) {
        case SPU_REV_MODE_ECHO:
            D_800AB254.feedback = 0x7F;
            D_800AB254.delay = 0x7F;
            break;
        case SPU_REV_MODE_DELAY:
            D_800AB254.feedback = 0;
            D_800AB254.delay = 0x7F;
            break;
        default:
            D_800AB254.feedback = 0;
            D_800AB254.delay = 0;
            break;
        }
    }
    if (setAll || mask & SPU_REV_DELAYTIME) {
        switch (D_800AB254.mode) {
        case SPU_REV_MODE_ECHO:
        case SPU_REV_MODE_DELAY:
            setDelay = 1;
            if (!setMode) {
                copyReverbEntry(
                    (char*)&entry, (char*)&D_800AB704[D_800AB254.mode],
                    sizeof(struct rev_param_entry));
                entry.flags = SPU_REV_ATTR_MLSAME | SPU_REV_ATTR_MRSAME |
                              SPU_REV_ATTR_MLCOMB1 | SPU_REV_ATTR_DLSAME |
                              SPU_REV_ATTR_MLAPF1 | SPU_REV_ATTR_MRAPF1;
            }
            D_800AB254.delay = attr->delay;
            entry.mLSAME = ((D_800AB254.delay << 13) / 0x7F) - entry.dAPF1;
            entry.mRSAME = ((D_800AB254.delay << 12) / 0x7F) - entry.dAPF2;
            entry.mLCOMB1 =
                ((D_800AB254.delay << 12) / 0x7F) + entry.mRCOMB1;
            entry.dLSAME = ((D_800AB254.delay << 12) / 0x7F) + entry.dRSAME;
            entry.mLAPF1 = ((D_800AB254.delay << 12) / 0x7F) + entry.mLAPF2;
            entry.mRAPF1 = ((D_800AB254.delay << 12) / 0x7F) + entry.mRAPF2;
            break;
        }
    }
    if (setAll || mask & SPU_REV_FEEDBACK) {
        switch (D_800AB254.mode) {
        case SPU_REV_MODE_ECHO:
        case SPU_REV_MODE_DELAY:
            setFeedback = 1;
            if (!setMode) {
                if (!setDelay) {
                    copyReverbEntry((char*)&entry,
                                    (char*)&D_800AB704[D_800AB254.mode],
                                    sizeof(struct rev_param_entry));
                    entry.flags = SPU_REV_ATTR_VWALL;
                } else {
                    entry.flags |= SPU_REV_ATTR_VWALL;
                }
            }
            D_800AB254.feedback = attr->feedback;
            entry.vWALL = (D_800AB254.feedback * 0x8100) / 0x7F;
            break;
        }
    }
    if (setMode) {
        wasEnabled = (SPUR(spucnt) >> 7) & 1;
        if (wasEnabled) {
            cnt = SPUR(spucnt);
            cnt &= ~0x80;
            SPUW(spucnt, cnt);
        }
    }
    if (!setMode) {
        if (setAll || mask & SPU_REV_DEPTHL) {
            SPUW(rev_vol.left, attr->depth.left);
            D_800AB254.depth.left = attr->depth.left;
        }
        if (setAll || mask & SPU_REV_DEPTHR) {
            SPUW(rev_vol.right, attr->depth.right);
            D_800AB254.depth.right = attr->depth.right;
        }
    } else {
        SPUW(rev_vol.left, 0);
        SPUW(rev_vol.right, 0);
        D_800AB254.depth.left = 0;
        D_800AB254.depth.right = 0;
    }
    if (setMode || setDelay || setFeedback) {
        func_80080BB4(&entry);
    }
    if (clearWorkArea) {
        func_8007847C(D_800AB254.mode);
    }
    if (setMode) {
        func_80078F64(SPU_RXX_REV_WA_START_ADDR, D_800AB250, 0);
        if (wasEnabled) {
            cnt = SPUR(spucnt);
            cnt |= 0x80;
            SPUW(spucnt, cnt);
        }
    }
    return 0;
}
