typedef unsigned char UCHAR;
void clearWordBuffer();
typedef struct {
    UCHAR pad0[8396];
    u32 kp1;
    UCHAR pad1[32];
    u32 kp2;
    UCHAR pad2[6296];
    u32 sys;
    UCHAR pad3[96];
    u32 status;
    UCHAR pad4[19158];
    u8 keyidx;
    UCHAR pad5[367];
    s16 roomold;
    s16 cutold;
    UCHAR pad6[46070];
    s16 f0;
    UCHAR padf0[74];
    s16 f1;
    UCHAR padf1[74];
    s16 f2;
    UCHAR padf2[74];
    s16 f3;
    UCHAR padf3[84];
    u8 mainkey;
    UCHAR padm[35301];
    s8 moji;
} GLOBAL;
extern GLOBAL gGpuWork;
#define G gGpuWork
/**
 * Clears and reinitializes the main game-work state, resetting fades, room/cut history, pad state,
 * system flags, and key index defaults.
 */
void initGlobal(void) {
    register GLOBAL *pG = &G;
    clearWordBuffer(&pG->status, 0x1419);
    G.f0 = -1;
    G.f1 = -1;
    G.f2 = -1;
    G.f3 = -1;
    G.cutold = -1;
    G.roomold = -1;
    G.kp1 = 0xFFFF0000;
    G.kp2 = 0xFFFF0000;
    G.moji = 0;
    G.sys &= 0x010008D9;
    G.keyidx = G.mainkey;
    pG->status |= 0x80000000U;
}
