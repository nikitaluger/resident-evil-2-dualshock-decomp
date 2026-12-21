/* identical to func_80097E3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void padPollPort();
s32 func_80096528();
s32 updatePadPortState();
extern s32 gPadPortIndex;
extern s32 gPadStateStep;
extern s32 gPadPortMax;
extern char gPadActCount[];
extern void *gPadIoBase;
extern char gPadPorts[];

typedef struct {
    char pad0[0xA];
    s16 mA;
} Rec_func_80097E3C_D_800C3A34;

/**
 * Runs one polling pass over the pad ports starting at gPadPortIndex. The first port receives the
 * caller's command (0 restarts its actuator count, other values feed the port state machine and poll
 * it, -9 skips it); after resetting the state-machine step and JOY_CTRL, the pass advances to the next
 * port and repeats while func_80096528 asks to continue. Called from the pad driver state machine.
 */
void padGetStatus(s32 cmd) {
    s32 nextIndex;
    s32 mode;
    s32 result;
    char *port;
    char *ports;
    char *actCounts;
    s32 skipCmd;

    mode = cmd;
    ports = gPadPorts;
    skipCmd = -9;
    actCounts = gPadActCount;
loop:
    port = (char *)((gPadPortIndex * 0xF0) + (s32)ports);
    if (mode != skipCmd) {
        if (mode == 0) {
            *(s32 *)(actCounts + (gPadPortIndex * 4)) = 0;
        } else {
            updatePadPortState(port, mode);
            padPollPort(port);
        }
    }
    gPadStateStep = 0;
    ((Rec_func_80097E3C_D_800C3A34 *) gPadIoBase)->mA = 0;
    nextIndex = gPadPortIndex + 1;
    gPadPortIndex = nextIndex;
    if (gPadPortMax >= nextIndex) {
        result = func_80096528((char *)((nextIndex * 0xF0) + (s32)ports));
    } else {
        result = 1;
    }
    mode = 0xFFFF;
    if (result == 0) {
        goto loop;
    }
}
