/* identical to func_80098308 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void padSetupCmd43(void *arg0, s32 arg1);
void padCmdModeDispatch(u8 *arg0);

typedef struct {
    u8 pad00[0x14];
    void (*callback)();
    u8 pad18[0x24];
    u8 *rxBuf;
    u8 pad40[0x06];
    u8 state;
    u8 pad47[0xA1];
    u8 cmdStatus;
} PadCmd;

/**
 * Steps the pad command state machine: handles the 0xF3 response case, then
 * dispatches by port state (idle, active, or error) or calls the port callback.
 */
s32 padCmdStateStep(PadCmd *p) {
    if (p->rxBuf[0] == 0xF3 && p->cmdStatus == 0) {
        padSetupCmd43(p, 0);
    } else {
        switch (p->state) {
        case 0:
        case 0xFF:
            break;
        case 1:
            padSetupCmd43(p, 1);
            break;
        case 0xFE:
            padSetupCmd43(p, 0);
            break;
        default:
            if (p->callback != NULL) {
                p->callback();
            } else {
                padCmdModeDispatch((u8 *)p);
            }
            break;
        }
    }
    return 0;
}
