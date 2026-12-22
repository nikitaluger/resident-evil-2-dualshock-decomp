extern u8 gCbufId;
extern unsigned short gVmFrame;
extern signed short gVmDispBufInvert;
extern signed int gPadPress;
extern signed int gSystemFlg;
extern unsigned char gMovieId;
extern signed char gSkipState;
extern char gBgWork[];
extern char gVmWork[];
extern char gVmDisp[];

typedef struct {
    unsigned char pad00[0x10];
    unsigned char f10;
    unsigned char pad11[3];
    unsigned char f14;
    unsigned char f15;
    unsigned char f16;
    unsigned char pad17;
    unsigned short f18;
    unsigned char pad1A[6];
    unsigned short f20;
} SP;

typedef struct {
    unsigned char pad00[0x5A];
    unsigned short f5A;
    unsigned short f5C;
} SQ;

typedef struct {
    signed int f0;
    signed int f4;
} SPkt;

void DrawSync(signed int arg0);
signed int vsyncService(signed int arg0);
void *sendDrawEnvPacket(void *arg0);
signed int PutDispEnv(void *arg0);
void clearImageRect(void *arg0, signed int arg1, signed int arg2, signed int arg3);
void fadeInMovieVolume(void);
signed int updateVmFrame(void);
void updatePadInput(signed int arg0);
void stopMoviePlayback(void);

/**
 * Updates the display each frame: submits draw/disp envs, handles fade packets, advances the frame
 * counter, and transitions display state based on input/status.
 */
void displayFrameUpdate(void) {
    SPkt pkt;
    signed int temp_a0;
    signed int temp_v1;
    signed int var_v0;
    signed int var_v0_3;
    unsigned char *p1;
    char *p;
    SQ *q;
    signed int mask;

    DrawSync(0);
    vsyncService(2);
    p1 = &gCbufId;
    p = gBgWork;
    sendDrawEnvPacket((void *)(((*p1) * 0x98) + p));
    p += 0x5C;
    PutDispEnv((void *)(((*p1) * 0x98) + p));
    p = gVmWork;
    q = (SQ *)gVmDisp;
    if (gVmFrame < 2U) {
        mask = 0xF00000;
        if (gVmDispBufInvert == 0) {
            var_v0 = (*p1) != 0;
        } else {
            var_v0 = (*p1) == 0;
        }
        pkt.f0 = -var_v0 & mask;
        if (q->f5C == 1) {
            pkt.f4 = 0xF001E0;
        } else {
            pkt.f4 = 0xF00140;
        }
        clearImageRect(&pkt, 0, 0, 0);
        if (((SP *)p)->f18 == 0) {
            *(volatile signed int *)&gSystemFlg |= 0x8000;
            if (gMovieId != 0x11) {
                fadeInMovieVolume();
            }
        }
    }
    ((SP *)p)->f18++;
    temp_a0 = updateVmFrame();
    if ((((unsigned char *)p)[0x15] == 0) && (((unsigned char *)p)[0x14] == 0)) {
        var_v0_3 = 0;
        do {
        } while (var_v0_3 == 0);
    }
    var_v0_3 = temp_a0 << 16;
    temp_v1 = var_v0_3 >> 16;
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            ((SP *)p)->f16 = 1;
            gSkipState = 0;
        } else {
            signed int f5a;
            f5a = q->f5A;
            ((SP *)p)->f16 = 2;
            gSkipState = 2;
            q->f5A = (unsigned short)((f5a & 0xFF7F) | 0x40);
        }
    } else if ((((q->f5A & 2) || ((unsigned short)((SP *)p)->f18 >= 0x3DU)) && (((SP *)p)->f20 != 0))) {
        updatePadInput(temp_a0);
        if (gPadPress & 0x800) {
            signed int f5a;
            f5a = q->f5A;
            ((SP *)p)->f16 = 2;
            gSkipState = 2;
            q->f5A = (unsigned short)((f5a & 0xFF7F) | 0x40);
        }
    }
    if ((((SP *)p)->f16 != 0) && (((SP *)p)->f18 & 1)) {
        ((SP *)p)->f18 = 0;
        ((SP *)p)->f10++;
        stopMoviePlayback();
    }
}
