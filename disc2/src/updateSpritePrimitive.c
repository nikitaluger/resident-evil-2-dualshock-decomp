/* identical to func_8003317C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad00[2];
    u16 f2;
    u8 pad04[0x48];
    u16 f4C;
    u16 f4E;
    u16 f50;
    u8 pad52[2];
    u16 f54;
    u16 f56;
} S75D8;

typedef struct {
    s32 f0[2];
    s32 f8;
    u8 pad0C[5];
    u8 f11;
} S7670;

extern S75D8 gDrawParams;
extern S7670 gMovieWork;
extern u16 D_800D75DC;
extern u16 D_800D75DE;
extern u16 gSeqTrackIdEnd;
extern s16 D_800DFAA2;
extern u8 gDrawBufferId;
extern u16 D_800D41F0;

void func_80094A10(s32 arg0, u16 arg1);
s32 func_80094994(s32 arg0, u16 arg1);
s32 func_80094A30(s32 arg0);

/**
 * Updates movie sprite/draw parameters for the current frame: latches the prior
 * value, selects the draw-buffer offset by display mode, then issues the MDEC
 * DMA/setup calls for the active movie work buffers.
 */
void updateSpritePrimitive(void) {
    S75D8 *draw;
    S7670 *movie;
    s16 mode;

    movie = &gMovieWork;
    draw = &gDrawParams;
    D_800D75DE = D_800D75DC;
    mode = D_800DFAA2;
    if (mode == 0) {
        s32 drawBufferOffset;
        drawBufferOffset = gDrawBufferId != 0;
        gDrawParams.f2 = -drawBufferOffset & 0xF0;
    } else {
        s32 drawBufferOffset;
        drawBufferOffset = gDrawBufferId == 0;
        gDrawParams.f2 = -drawBufferOffset & 0xF0;
    }
    draw->f56 = 0;
    draw->f2 = draw->f2 + draw->f50;
    func_80094994(movie->f0[movie->f11], D_800D41F0);
    func_80094A10(movie->f8, draw->f54);
    func_80094A30(0);
}
