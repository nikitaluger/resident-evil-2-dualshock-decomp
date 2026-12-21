void func_800333E0(u32 arg0);
void setSpuCdExtReverbMix(s32 arg0, s32 arg1, s32 arg2);
void func_80090680(void *arg0, s32 arg1);
void prepareSpritePrimitive(s32 arg0);
u32 startMovieStream(u32 arg0);
void finishMoviePlayback(void);
void stopFade(s32 arg0);
void bgSetMode(u32 arg0, u32 arg1);

extern u8 movieImageRect0;
extern u8 movieImageRect1;
extern s32 gWorkAllocPtr[];
extern u8 movieIndex;
extern u16 movieAttribute;
extern u16 movieIsRgb24;
extern u16 D_800D7636;
extern u8 gMovieWork[];
extern u8 movieState;
extern u8 D_800D763D;
extern u8 D_800D763E;
extern u16 D_800D7640;

typedef struct {
    s16 v[4];
} MovieImagePkt;

typedef struct {
    u8 pad0[0x10];
    u8 frameNo;        /* 0x10: movie frame counter */
    u8 pad11[4];
    u8 status;         /* 0x15: 0 = stream running, 1 = stream error */
    u8 pad16[2];
    s16 displayFrame;  /* 0x18 */
} MovieWork;

/**
 * Movie-sequence state 0: prepares the next movie frame.
 * Uploads the letterbox image(s) to VRAM, configures the SPU attributes,
 * starts the STR stream for the current movie, and advances either the movie
 * state or the movie work frame counter so the display state can run next.
 */
void startMoviePlayback(void) {
    MovieImagePkt imagePkt0;
    MovieImagePkt imagePkt1;
    MovieWork *pMovieWork;

    pMovieWork = (MovieWork *)gMovieWork;
    imagePkt0 = *(MovieImagePkt *)&movieImageRect0;
    imagePkt1 = *(MovieImagePkt *)&movieImageRect1;
    if (movieAttribute & 8) {
        func_800333E0(D_800D7636);
        setSpuCdExtReverbMix(0, 0, 1);
        if (movieIsRgb24 == 1) {
            if (movieAttribute & 4) {
                *(s32 *)&imagePkt0.v[2] = 0xF000A0;
                func_80090680(&imagePkt0, (gWorkAllocPtr[0] + 0xF) & ~0xF);
                gWorkAllocPtr[0] += 0x12C10;
                func_80090680(&imagePkt1, (gWorkAllocPtr[0] + 0xF) & ~0xF);
                gWorkAllocPtr[0] += 0x3C10;
            } else {
                func_80090680(&imagePkt0, (gWorkAllocPtr[0] + 0xF) & ~0xF);
                gWorkAllocPtr[0] += 0x25810;
            }
            prepareSpritePrimitive(0);
        }
        if (startMovieStream(movieIndex) != 0) {
            finishMoviePlayback();
            pMovieWork->status = 1;
            pMovieWork->frameNo = pMovieWork->frameNo + 2;
            return;
        }
        pMovieWork->status = 0;
        pMovieWork->displayFrame = 0;
        pMovieWork->frameNo = pMovieWork->frameNo + 1;
        return;
    }
    if (D_800D763E != 0) {
        finishMoviePlayback();
        movieState += 2;
    } else {
        func_800333E0(D_800D7636);
        setSpuCdExtReverbMix(0, 0, 1);
        if (startMovieStream(movieIndex) != 0) {
            finishMoviePlayback();
            D_800D763D = 1;
            movieState += 2;
        } else {
            D_800D763D = 0;
            if (movieAttribute & 1) {
                stopFade(0);
                bgSetMode(1, 0);
            }
            D_800D7640 = 0;
            movieState += 1;
        }
    }
}
