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

extern u8 gVmWork[];
extern u8 gVmDisp[];
extern u16 *gVmFramePtr;
extern u8 gMovieTbl[];
extern u8 D_800A2170[];
extern u8 D_800A2182[];
extern u8 D_800A2188[];
extern u8 gCdFileInfoTable[];
extern u8 gCdSeekPos[];
extern u8 gCdStreamFilterParam[];
extern u8 gCdStreamFilterChannel;
extern u16 gMovieIsrgb24;
extern u32 *gMovieAttrPtr;
extern s32 mdecDecodeSliceCallback;
void fadeMovieVolume(void);
void setStreamRing(u32 *arg0, s32 arg1);
void StSetStream(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
u8 *framesToTimecode(u32 arg0, u8 *arg1);
void dsCQEnqueue(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void dsQueueReadAtPos(u8 *arg0, s32 arg1);
s32 StGetNext(s32 *arg0, void **arg1);
s32 vsyncService(s32 arg0);
void mdecInit(s32 arg0);
void dsSetIntrFlag1(u32 arg0);
void func_80095004(u32 *arg0, u32 arg1);
void freeStreamRing(u32 *arg0);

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
 * Starts a movie/bitstream CD read for the given movie entry.
 * Initializes movie work/display state, computes the CD sector from the movie/file-position tables,
 * issues CD mode/seek/read commands, waits for the first sector header, then configures display
 * dimensions from the header. Returns 0 on success, or 1 if the read header never becomes ready.
 */
u32 startMovieStream(u32 movieId) {
    s8 *vmWork = (s8 *)gVmWork;
    s8 *vmDisp = (s8 *)gVmDisp;
    u8 *readHeader;
    u32 *bsBuff;
    u32 timeout;
    u32 sectorOffset;
    u8 *filePos;
    u32 startSector;
    u8 cdModeParam[4];
    u8 *cdLoc;
    u8 *cdChannel;

    (((Rec_func_80032CE8_pWork *) vmWork)->mC) = M2C_FIELD(D_800A2170 + (movieId << 5), u16 *, 0);
    (((Rec_func_80032CE8_pWork *) vmWork)->m11) = 0;
    (((Rec_func_80032CE8_pWork *) vmWork)->m0) = (u32)gMovieAttrPtr + 4 + 0xB000;
    if (((((Rec_func_80032CE8_pDisp *) vmDisp)->m5A) & 0x100) != 0) {
        (((Rec_func_80032CE8_pWork *) vmWork)->m4) = (((Rec_func_80032CE8_pWork *) vmWork)->m0) + M2C_FIELD(D_800A2182 + (movieId << 5), u16 *, 0);
    } else {
        (((Rec_func_80032CE8_pWork *) vmWork)->m4) = (((Rec_func_80032CE8_pWork *) vmWork)->m0);
    }
    (((Rec_func_80032CE8_pWork *) vmWork)->m8) = (((Rec_func_80032CE8_pWork *) vmWork)->m4) + M2C_FIELD(D_800A2182 + (movieId << 5), u16 *, 0);
    (((Rec_func_80032CE8_D_800D763C *) gVmFramePtr)->m2) = 0;
    (((Rec_func_80032CE8_D_800D763C *) gVmFramePtr)->m0) = 0;

    fadeMovieVolume();
    setStreamRing(gMovieAttrPtr + 1, 0x16);
    StSetStream(1, 0, 0xFFFFFFF, 0, 0);

    sectorOffset = M2C_FIELD(D_800A2188 + (movieId << 5), u16 *, 0);
    filePos = gCdFileInfoTable + M2C_FIELD(gMovieTbl + (movieId << 5), u32 *, 0) * 8;
    startSector = ((u32)(((Rec_func_80032CE8_pFpos *) filePos)->m6) << 16) + (((Rec_func_80032CE8_pFpos *) filePos)->m4);
    if (sectorOffset != 0) {
        startSector += sectorOffset * 5;
    }
    (((Rec_func_80032CE8_pWork *) vmWork)->m1C) = (s32)startSector;
    cdLoc = gCdSeekPos;
    framesToTimecode(startSector, cdLoc);

    cdChannel = gCdStreamFilterParam;
    gCdStreamFilterChannel = 1;
    (((Rec_func_80032CE8_pChannel *) cdChannel)->m0) = 1;
    cdModeParam[0] = 0xA8;
    dsCQEnqueue(9, (u8 *)0, 0, -1);
    dsCQEnqueue(0xE, cdModeParam, 0, -1);
    dsCQEnqueue(0xD, cdChannel, 0, -1);
    dsQueueReadAtPos(cdLoc, 0x1C8);

    for (timeout = 0; StGetNext((s32 *)&bsBuff, (void **)&readHeader) != 0;) {
        vsyncService(0);
        if (++timeout >= 0xB5) {
            return 1;
        }
    }

    mdecInit(0);
    dsSetIntrFlag1((u32)&mdecDecodeSliceCallback);
    func_80095004(bsBuff, M2C_FIELD(vmWork, u32 *, (((Rec_func_80032CE8_pWork *) vmWork)->m11) * 4));

    (((Rec_func_80032CE8_pDisp *) vmDisp)->m6) = (((Rec_func_80032CE8_D_800D763C *) gVmFramePtr)->m4) = ((((Rec_func_80032CE8_pRead_header *) readHeader)->m12) + 8) & 0xFFF0;
    (((Rec_func_80032CE8_pDisp *) vmDisp)->m54) = (((Rec_func_80032CE8_D_800D763C *) gVmFramePtr)->m4) * ((gMovieIsrgb24 == 1) ? 12 : 8);
    (((Rec_func_80032CE8_pDisp *) vmDisp)->m4C) = ((((Rec_func_80032CE8_pRead_header *) readHeader)->m10) != 320) ? 0x30 : 0;
    (((Rec_func_80032CE8_pDisp *) vmDisp)->m58) = ((u32)(((Rec_func_80032CE8_pRead_header *) readHeader)->m10) + 8) >> 4;
    (((Rec_func_80032CE8_D_800D763C *) gVmFramePtr)->m0) = (((Rec_func_80032CE8_D_800D763C *) gVmFramePtr)->m2) = (((Rec_func_80032CE8_pRead_header *) readHeader)->m8);
    freeStreamRing(bsBuff);
    return 0;
}
