#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)

void clearPadVibration(void);
extern u8 gMovieInfoTable[];
extern s32 gWorkAllocPtr;
extern s32 gSysFlag[];
extern u16 gMovieRgbMode;
struct S8L { s8 x; };
extern struct S8L movieIndex;
extern u8 gDrawParams[];
extern s32 gMovieCtrl;
extern u8 gMovieWork[];
extern void *gCdResultPtr;
extern s8 gSkipState;
extern u8 gCdResultBuf[];
extern s32 sCdVolume;
extern s32 gMovieDataPtr;
extern u8 gBgmVolume;

/**
 * Initialises the movie player work for the movie selected by movieNo.
 *
 * It resolves the movie's buffer, copies dimensions, frame size, volume and
 * flags from the movie table entry into the movie and audio work areas, and
 * raises the system movie flag.
 */
void initMovieWork(s32 movieNo, s32 baseAddr) {
    u8 *work = gMovieWork;
    u8 *mv = gDrawParams;
    u8 *pMovie = (u8 *)((movieNo << 5) + (s32)gMovieInfoTable);
    u16 value;
    s16 frameSize;

    switch (M2C_FIELD(pMovie, u16 *, 0x14)) {
        case 0:
            baseAddr = 0x80198000;
            break;
        case 1:
            baseAddr = 0x8014FC20;
            break;
        case 2:
            baseAddr = gWorkAllocPtr;
            break;
    }

    movieIndex.x = (s8)movieNo;
    value = M2C_FIELD(pMovie, u16 *, 0xC);
    gMovieDataPtr = baseAddr + 8;
    sCdVolume = baseAddr + 0x20;
    gMovieRgbMode = value;
    value = M2C_FIELD(pMovie, u16 *, 0xA);
    gMovieCtrl = baseAddr;
    gCdResultPtr = gCdResultBuf;
    work[0x10] = 0;
    work[0x14] = 0;
    M2C_FIELD(work, u16 *, 0x12) = value;
    frameSize = 0x10;
    if (gMovieRgbMode == 1) {
        frameSize = 0x18;
    }
    M2C_FIELD(mv, s16 *, 0x52) = frameSize;
    M2C_FIELD(mv, s16 *, 4) = frameSize;
    M2C_FIELD(mv, s16 *, 0x4C) = (s16)M2C_FIELD(pMovie, s32 *, 0x10);
    M2C_FIELD(mv, u16 *, 0x50) = M2C_FIELD(pMovie, u16 *, 0x12);
    M2C_FIELD(mv, u16 *, 0x5A) = M2C_FIELD(pMovie, u16 *, 0x18);
    M2C_FIELD(mv, u16 *, 0x5C) = M2C_FIELD(pMovie, u16 *, 0xC);
    if (M2C_FIELD(mv, u16 *, 0x5A) & 2) {
        if (M2C_FIELD(work, u8 *, 0x16) == 2) {
            work[0x16] = 1;
            gSkipState = 2;
            M2C_FIELD(mv, u16 *, 0x5A) = (M2C_FIELD(mv, u16 *, 0x5A) & 0xFF7F) | 0x40;
        } else {
            work[0x16] = 0;
            gSkipState = 0;
        }
    } else {
        work[0x16] = 0;
    }
    M2C_FIELD(work, s16 *, 0xE) = (s16)((M2C_FIELD(pMovie, u16 *, 0x1A) * gBgmVolume) / 100);
    M2C_FIELD(work, s16 *, 0x18) = 0;
    work[0x17] = 0;
    M2C_FIELD(work, u16 *, 0x20) = M2C_FIELD(pMovie, u16 *, 8);
    gSysFlag[0] = (gSysFlag[0] | 0x200) & 0xFFFF7FFF;
    clearPadVibration();
}
