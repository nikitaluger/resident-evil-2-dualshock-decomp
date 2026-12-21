void padSendConfigMode(void *arg0, s32 arg1);
void padDispatchRequest(u8 *arg0);

/* One direct-connected controller port (same layout as the padPort used by
 * padInitDirect). Only the fields this state machine touches are named. */
typedef struct {
    u8 pad00[0x0C];
    void *actEntry;         /* 0x0C actuator table entry */
    void *self;             /* 0x10 pointer to this port */
    void (*handler)();      /* 0x14 optional per-port callback */
    u8 pad18[0x18];
    u8 *padBuf;             /* 0x30 controller receive buffer */
    u8 pad34[8];
    u8 *rxBuf;              /* 0x3C per-port receive work buffer */
    u8 *txBuf;              /* 0x40 per-port transmit work buffer */
    u8 pad44[2];
    u8 request;             /* 0x46 pending request code */
    u8 pad47[0xA1];
    u8 configFlag;          /* 0xE8 non-zero while in configuration mode */
} PadPort;

/**
 * Runs the pad port state machine: when the controller reports the config-mode
 * ID (0xF3) while the port is not marked as configured, it sends the exit-config
 * command; otherwise it acts on the pending request code (enter/leave config) or
 * hands control to the port callback / request dispatcher. Returns 0.
 */
s32 padProcessPort(PadPort *port) {
    if (port->rxBuf[0] == 0xF3 && port->configFlag == 0) {
        padSendConfigMode(port, 0);
    } else {
        switch (port->request) {
        case 0:
        case 0xFF:
            break;
        case 1:
            padSendConfigMode(port, 1);
            break;
        case 0xFE:
            padSendConfigMode(port, 0);
            break;
        default:
            if (port->handler != NULL) {
                port->handler();
            } else {
                padDispatchRequest((u8 *)port);
            }
            break;
        }
    }
    return 0;
}
