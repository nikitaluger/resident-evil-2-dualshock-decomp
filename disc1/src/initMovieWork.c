#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)

void padVibInit(void);
extern u8 gMovieTbl[];
extern s32 gRodemBufPtr;
extern s32 gSystemFlg[];
extern u16 gMovieIsrgb24;
struct S8L { s8 x; };
extern struct S8L gMovieId;
extern u8 gVmDisp[];
extern s32 gVmFramePtr;
extern u8 gVmWork[];
extern void *gMovieResultPtr;
extern s8 D_800DFD5B;
extern u8 gMovieResultBuf[];
extern s32 gMovieAttrPtr;
extern s32 gMovieFilePtr;
extern u8 gVolumeBgm;

/**
 * Initializes movie playback for a movie id: picks the frame buffer for the movie's work type, fills
 * the VM work and display state from the movie table entry, and sets the frame, attribute and file
 * pointers. Also derives the Isrgb24/end-of-movie flags and initializes pad vibration.
 */
void initMovieWork(s32 movieId, s32 frameBuf) {
    u8 *vmWork = gVmWork;
    u8 *vmDisp = gVmDisp;
    u8 *movie = (u8 *)((movieId << 5) + (s32)gMovieTbl);
    u16 v;
    s16 width;

    switch (M2C_FIELD(movie, u16 *, 0x14)) {
        case 0:
            frameBuf = 0x80198000;
            break;
        case 1:
            frameBuf = 0x8014FC20;
            break;
        case 2:
            frameBuf = gRodemBufPtr;
            break;
    }

    gMovieId.x = (s8)movieId;
    v = M2C_FIELD(movie, u16 *, 0xC);
    gMovieFilePtr = frameBuf + 8;
    gMovieAttrPtr = frameBuf + 0x20;
    gMovieIsrgb24 = v;
    v = M2C_FIELD(movie, u16 *, 0xA);
    gVmFramePtr = frameBuf;
    gMovieResultPtr = gMovieResultBuf;
    vmWork[0x10] = 0;
    vmWork[0x14] = 0;
    M2C_FIELD(vmWork, u16 *, 0x12) = v;
    width = 0x10;
    if (gMovieIsrgb24 == 1) {
        width = 0x18;
    }
    M2C_FIELD(vmDisp, s16 *, 0x52) = width;
    M2C_FIELD(vmDisp, s16 *, 4) = width;
    M2C_FIELD(vmDisp, s16 *, 0x4C) = (s16)M2C_FIELD(movie, s32 *, 0x10);
    M2C_FIELD(vmDisp, u16 *, 0x50) = M2C_FIELD(movie, u16 *, 0x12);
    M2C_FIELD(vmDisp, u16 *, 0x5A) = M2C_FIELD(movie, u16 *, 0x18);
    M2C_FIELD(vmDisp, u16 *, 0x5C) = M2C_FIELD(movie, u16 *, 0xC);
    if (M2C_FIELD(vmDisp, u16 *, 0x5A) & 2) {
        if (M2C_FIELD(vmWork, u8 *, 0x16) == 2) {
            vmWork[0x16] = 1;
            D_800DFD5B = 2;
            M2C_FIELD(vmDisp, u16 *, 0x5A) = (M2C_FIELD(vmDisp, u16 *, 0x5A) & 0xFF7F) | 0x40;
        } else {
            vmWork[0x16] = 0;
            D_800DFD5B = 0;
        }
    } else {
        vmWork[0x16] = 0;
    }
    M2C_FIELD(vmWork, s16 *, 0xE) = (s16)((M2C_FIELD(movie, u16 *, 0x1A) * gVolumeBgm) / 100);
    M2C_FIELD(vmWork, s16 *, 0x18) = 0;
    vmWork[0x17] = 0;
    M2C_FIELD(vmWork, u16 *, 0x20) = M2C_FIELD(movie, u16 *, 8);
    gSystemFlg[0] = (gSystemFlg[0] | 0x200) & 0xFFFF7FFF;
    padVibInit();
}
