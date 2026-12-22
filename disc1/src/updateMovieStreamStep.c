void setMovieVolume(u32 arg0);
void spuSetInputMix(s32 arg0, s32 arg1, s32 arg2);
void storeImageRect(void *arg0, s32 arg1);
void DrawSync(s32 arg0);
u32 startMovieStream(u32 arg0);
void stopMoviePlayback(void);
void clearFadeSlot(s32 arg0);
void bgSetMode(u32 arg0, u32 arg1);

extern u8 D_80010AE0;
extern u8 D_80010AE8;
extern s32 gRodemBufPtr[];
extern u8 gMovieId;
extern u16 gVmDispAttribute;
extern u16 gVmDispIsRgb24;
extern u16 gMovieVolume;
extern u8 gVmWork[];
extern u8 gVmRno;
extern u8 gVmStreamError;
extern u8 gVmStopRequest;
extern u16 gVmFrame;

typedef struct {
    s16 v[4];
} S32450Pkt;

/**
 * Advances movie stream playback state. Prepares stream buffers/rectangles, starts the movie stream,
 * and updates movie work flags and step counters based on playback status.
 */
void updateMovieStreamStep(void) {
    S32450Pkt rectA;
    S32450Pkt rectB;
    u8 *movieWork;
    s32 temp_v0;
    s32 var_v0;
    u8 var_v0_2;

    movieWork = gVmWork;
    rectA = *(S32450Pkt *)&D_80010AE0;
    rectB = *(S32450Pkt *)&D_80010AE8;
    if (gVmDispAttribute & 8) {
        setMovieVolume(gMovieVolume);
        spuSetInputMix(0, 0, 1);
        if (gVmDispIsRgb24 == 1) {
            if (gVmDispAttribute & 4) {
                *(s32 *)&rectA.v[2] = 0xF000A0;
                storeImageRect(&rectA, (gRodemBufPtr[0] + 0xF) & ~0xF);
                gRodemBufPtr[0] += 0x12C10;
                storeImageRect(&rectB, (gRodemBufPtr[0] + 0xF) & ~0xF);
                gRodemBufPtr[0] += 0x3C10;
            } else {
                storeImageRect(&rectA, (gRodemBufPtr[0] + 0xF) & ~0xF);
                gRodemBufPtr[0] += 0x25810;
            }
            DrawSync(0);
        }
        if (startMovieStream(gMovieId) != 0) {
            stopMoviePlayback();
            movieWork[0x15] = 1;
            movieWork[0x10] = movieWork[0x10] + 2;
            return;
        }
        movieWork[0x15] = 0;
        *(s16 *)(movieWork + 0x18) = 0;
        movieWork[0x10] = movieWork[0x10] + 1;
        return;
    }
    if (gVmStopRequest != 0) {
        stopMoviePlayback();
        gVmRno += 2;
    } else {
        setMovieVolume(gMovieVolume);
        spuSetInputMix(0, 0, 1);
        if (startMovieStream(gMovieId) != 0) {
            stopMoviePlayback();
            gVmStreamError = 1;
            gVmRno += 2;
        } else {
            gVmStreamError = 0;
            if (gVmDispAttribute & 1) {
                clearFadeSlot(0);
                bgSetMode(1, 0);
            }
            gVmFrame = 0;
            gVmRno += 1;
        }
    }
}
