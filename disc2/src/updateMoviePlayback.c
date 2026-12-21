s32 vblankTimer(s32 arg0);
extern u8 gDrawBufferId;
extern unsigned short D_800D7640;
extern signed short D_800DFAA2;
extern signed int D_800CE2B4;
extern signed int gSysFlag;
extern unsigned char movieIndex;
extern signed char D_800DFD13;
extern char dispEnvTable[];
extern char gMovieWork[];
extern char gDrawParams[];

typedef struct {
    unsigned char pad00[0x10];
    unsigned char step;
    unsigned char pad11[3];
    unsigned char f14;
    unsigned char f15;
    unsigned char state;
    unsigned char pad17;
    unsigned short frame;
    unsigned char pad1A[6];
    unsigned short f20;
} MovieWork;

typedef struct {
    unsigned char pad00[0x5A];
    unsigned short flags;
    unsigned short mode;
} MovieCtrl;

typedef struct {
    signed int f0;
    signed int f4;
} DrawParam;

void prepareSpritePrimitive(signed int arg0);
signed int vblankTimer(signed int arg0);
void *submitSpritePacket(void *arg0);
signed int putDispEnv(void *arg0);
void clearImageRect(void *arg0, signed int arg1, signed int arg2, signed int arg3);
void func_80033338(void);
signed int advanceMovieFrame(void);
void func_80038BD8(signed int arg0);
void finishMoviePlayback(void);

/**
 * Advances FMV playback by one frame. Sets up the double-buffered draw and
 * display environments for the active slot, draws the letterbox bars, and
 * polls playback and input to decide whether the movie should end or be
 * skipped. Updates the movie work frame/state counters and redraws when the
 * state changes.
 */
void updateMoviePlayback(void) {
    DrawParam param;
    signed int input;
    signed int inputCode;
    signed int offset;
    signed int tmp;
    unsigned char *envIndexPtr;
    char *ptr;
    MovieCtrl *ctrl;
    signed int mask;

    prepareSpritePrimitive(0);
    vblankTimer(2);
    envIndexPtr = &gDrawBufferId;
    ptr = dispEnvTable;
    submitSpritePacket((void *)(((*envIndexPtr) * 0x98) + ptr));
    ptr += 0x5C;
    putDispEnv((void *)(((*envIndexPtr) * 0x98) + ptr));
    ptr = gMovieWork;
    ctrl = (MovieCtrl *)gDrawParams;
    if (D_800D7640 < 2U) {
        mask = 0xF00000;
        if (D_800DFAA2 == 0) {
            offset = (*envIndexPtr) != 0;
        } else {
            offset = (*envIndexPtr) == 0;
        }
        param.f0 = -offset & mask;
        if (ctrl->mode == 1) {
            param.f4 = 0xF001E0;
        } else {
            param.f4 = 0xF00140;
        }
        clearImageRect(&param, 0, 0, 0);
        if (((MovieWork *)ptr)->frame == 0) {
            *(volatile signed int *)&gSysFlag |= 0x8000;
            if (movieIndex != 0x11) {
                func_80033338();
            }
        }
    }
    ((MovieWork *)ptr)->frame++;
    input = advanceMovieFrame();
    if ((((unsigned char *)ptr)[0x15] == 0) && (((unsigned char *)ptr)[0x14] == 0)) {
        tmp = 0;
        do {
        } while (tmp == 0);
    }
    tmp = input << 16;
    inputCode = tmp >> 16;
    if (inputCode != 0) {
        if (inputCode == 1) {
            ((MovieWork *)ptr)->state = 1;
            D_800DFD13 = 0;
        } else {
            signed int ctrlFlags;
            ctrlFlags = ctrl->flags;
            ((MovieWork *)ptr)->state = 2;
            D_800DFD13 = 2;
            ctrl->flags = (unsigned short)((ctrlFlags & 0xFF7F) | 0x40);
        }
    } else if ((((ctrl->flags & 2) || ((unsigned short)((MovieWork *)ptr)->frame >= 0x3DU)) && (((MovieWork *)ptr)->f20 != 0))) {
        func_80038BD8(input);
        if (D_800CE2B4 & 0x800) {
            signed int ctrlFlags;
            ctrlFlags = ctrl->flags;
            ((MovieWork *)ptr)->state = 2;
            D_800DFD13 = 2;
            ctrl->flags = (unsigned short)((ctrlFlags & 0xFF7F) | 0x40);
        }
    }
    if ((((MovieWork *)ptr)->state != 0) && (((MovieWork *)ptr)->frame & 1)) {
        ((MovieWork *)ptr)->frame = 0;
        ((MovieWork *)ptr)->step++;
        finishMoviePlayback();
    }
}
