/* identical to func_80032CE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern u8 gMovieWork[];
extern u8 gDrawParams[];
extern u16 *gMovieCtrl;
extern u8 gMovieInfoTable[];
extern u8 D_800A212C[];
extern u8 D_800A213E[];
extern u8 D_800A2144[];
extern u8 gCdFileLocTable[];
extern u8 gCdPosBuffer[];
extern u8 gCdStreamChannel[];
extern u8 gCdFilterChannel;
extern u16 gMovieRgbMode;
extern u32 *sCdVolume;
extern s32 stepMovieFrameDisplay;
void fadeOutCdVolume(void);
void initMovieSlots(u32 *arg0, s32 arg1);
void startMovieJob(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
u8 *cdIntToPos(u32 arg0, u8 *arg1);
void CdIssueCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void dsStartStream(u8 *arg0, s32 arg1);
s32 acquireMovieFrameSlot(s32 *arg0, void **arg1);
s32 vblankTimer(s32 arg0);
void mdecInitOrRestart(s32 arg0);
void installMdecOutDmaIntrHandler(u32 arg0);
void setupSpritePacket(u32 *arg0, u32 arg1);
void releaseMovieFrameSlot(u32 *arg0);

typedef struct {
    u32 m0;
    u32 m4;
    u32 m8;
    u16 mC;
    char padE[0x3];
    u8 m11;
    char pad12[0xA];
    s32 m1C;
} Rec_func_80032CE8_pWork;
typedef struct {
    char pad0[0x6];
    u16 m6;
    char pad8[0x44];
    u16 m4C;
    char pad4E[0x6];
    u16 m54;
    char pad56[0x2];
    u16 m58;
    u16 m5A;
} Rec_func_80032CE8_pDisp;
typedef struct {
    u16 m0;
    u16 m2;
    u16 m4;
} Rec_func_80032CE8_D_800D763C;
typedef struct {
    char pad0[0x4];
    u16 m4;
    u8 m6;
} Rec_func_80032CE8_pFpos;
typedef struct {
    u8 m0;
} Rec_func_80032CE8_pChannel;
typedef struct {
    char pad0[0x8];
    u16 m8;
    char padA[0x6];
    u16 m10;
    u16 m12;
} Rec_func_80032CE8_pRead_header;

/**
 * Sets up STR movie playback for the given movie index: prepares buffers, seeks/starts CD streaming,
 * reads the stream header, and configures decoder parameters.
 */
u32 startMovieStream(u32 arg0) {
    s8 *pWork = (s8 *)gMovieWork;
    s8 *pDisp = (s8 *)gDrawParams;
    u8 *pRead_header;
    u32 *pBs_buff;
    u32 Time_out;
    u32 Sector;
    u8 *pFpos;
    u32 Start;
    u8 Param[4];
    u8 *pLoc;
    u8 *pChannel;

    (((Rec_func_80032CE8_pWork *) pWork)->mC) = M2C_FIELD(D_800A212C + (arg0 << 5), u16 *, 0);
    (((Rec_func_80032CE8_pWork *) pWork)->m11) = 0;
    (((Rec_func_80032CE8_pWork *) pWork)->m0) = (u32)sCdVolume + 4 + 0xB000;
    if (((((Rec_func_80032CE8_pDisp *) pDisp)->m5A) & 0x100) != 0) {
        (((Rec_func_80032CE8_pWork *) pWork)->m4) = (((Rec_func_80032CE8_pWork *) pWork)->m0) + M2C_FIELD(D_800A213E + (arg0 << 5), u16 *, 0);
    } else {
        (((Rec_func_80032CE8_pWork *) pWork)->m4) = (((Rec_func_80032CE8_pWork *) pWork)->m0);
    }
    (((Rec_func_80032CE8_pWork *) pWork)->m8) = (((Rec_func_80032CE8_pWork *) pWork)->m4) + M2C_FIELD(D_800A213E + (arg0 << 5), u16 *, 0);
    (((Rec_func_80032CE8_D_800D763C *) gMovieCtrl)->m2) = 0;
    (((Rec_func_80032CE8_D_800D763C *) gMovieCtrl)->m0) = 0;

    fadeOutCdVolume();
    initMovieSlots(sCdVolume + 1, 0x16);
    startMovieJob(1, 0, 0xFFFFFFF, 0, 0);

    Sector = M2C_FIELD(D_800A2144 + (arg0 << 5), u16 *, 0);
    pFpos = gCdFileLocTable + M2C_FIELD(gMovieInfoTable + (arg0 << 5), u32 *, 0) * 8;
    Start = ((u32)(((Rec_func_80032CE8_pFpos *) pFpos)->m6) << 16) + (((Rec_func_80032CE8_pFpos *) pFpos)->m4);
    if (Sector != 0) {
        Start += Sector * 5;
    }
    (((Rec_func_80032CE8_pWork *) pWork)->m1C) = (s32)Start;
    pLoc = gCdPosBuffer;
    cdIntToPos(Start, pLoc);

    pChannel = gCdStreamChannel;
    gCdFilterChannel = 1;
    (((Rec_func_80032CE8_pChannel *) pChannel)->m0) = 1;
    Param[0] = 0xA8;
    CdIssueCommand(9, (u8 *)0, 0, -1);
    CdIssueCommand(0xE, Param, 0, -1);
    CdIssueCommand(0xD, pChannel, 0, -1);
    dsStartStream(pLoc, 0x1C8);

    for (Time_out = 0; acquireMovieFrameSlot((s32 *)&pBs_buff, (void **)&pRead_header) != 0;) {
        vblankTimer(0);
        if (++Time_out >= 0xB5) {
            return 1;
        }
    }

    mdecInitOrRestart(0);
    installMdecOutDmaIntrHandler((u32)&stepMovieFrameDisplay);
    setupSpritePacket(pBs_buff, M2C_FIELD(pWork, u32 *, (((Rec_func_80032CE8_pWork *) pWork)->m11) * 4));

    (((Rec_func_80032CE8_pDisp *) pDisp)->m6) = (((Rec_func_80032CE8_D_800D763C *) gMovieCtrl)->m4) = ((((Rec_func_80032CE8_pRead_header *) pRead_header)->m12) + 8) & 0xFFF0;
    (((Rec_func_80032CE8_pDisp *) pDisp)->m54) = (((Rec_func_80032CE8_D_800D763C *) gMovieCtrl)->m4) * ((gMovieRgbMode == 1) ? 12 : 8);
    (((Rec_func_80032CE8_pDisp *) pDisp)->m4C) = ((((Rec_func_80032CE8_pRead_header *) pRead_header)->m10) != 320) ? 0x30 : 0;
    (((Rec_func_80032CE8_pDisp *) pDisp)->m58) = ((u32)(((Rec_func_80032CE8_pRead_header *) pRead_header)->m10) + 8) >> 4;
    (((Rec_func_80032CE8_D_800D763C *) gMovieCtrl)->m0) = (((Rec_func_80032CE8_D_800D763C *) gMovieCtrl)->m2) = (((Rec_func_80032CE8_pRead_header *) pRead_header)->m8);
    releaseMovieFrameSlot(pBs_buff);
    return 0;
}
