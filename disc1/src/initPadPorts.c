void padConsumeField36();
s32 func_80096570();
s32 updatePadPortState();
extern s32 D_800C39DC;
extern s32 D_800C39E0;
extern s32 D_800C39F0;
extern char D_800C39F4[];
extern void *D_800C3A34;
extern char padPorts[];

typedef struct {
    char pad0[0xA];
    s16 mA;
} Rec_func_80097E3C_D_800C3A34;

/**
 * Initializes pad ports in a loop: for each port applies the requested init mode, resets pad state,
 * then queries the next port until initialization is complete.
 */
void initPadPorts(s32 mode) {
    s32 portIndex;
    s32 nextMode;
    s32 status;
    char *port;
    char *portsBase;
    char *portStateBase;
    s32 notReady;

    nextMode = mode;
    portsBase = padPorts;
    notReady = -9;
    portStateBase = D_800C39F4;
loop:
    port = (char *)((D_800C39DC * 0xF0) + (s32)portsBase);
    if (nextMode != notReady) {
        if (nextMode == 0) {
            *(s32 *)(portStateBase + (D_800C39DC * 4)) = 0;
        } else {
            updatePadPortState(port, nextMode);
            padConsumeField36(port);
        }
    }
    D_800C39E0 = 0;
    ((Rec_func_80097E3C_D_800C3A34 *)D_800C3A34)->mA = 0;
    portIndex = D_800C39DC + 1;
    D_800C39DC = portIndex;
    if (D_800C39F0 >= portIndex) {
        status = func_80096570((char *)((portIndex * 0xF0) + (s32)portsBase));
    } else {
        status = 1;
    }
    nextMode = 0xFFFF;
    if (status == 0) {
        goto loop;
    }
}
