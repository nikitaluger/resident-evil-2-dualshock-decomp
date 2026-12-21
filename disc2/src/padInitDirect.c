extern void padGetStatus(void);
extern void padSendCommand(void);
extern void padSetMode(void);
extern void updatePadActuators(void);
extern void padReadPort(void);
extern void padWritePort(void);
extern void padPollPort(void);
/* identical to padInitDirect in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct padPort {
    u8 pad00[0x0C];
    struct padPort *actEntry;   /* 0x0C actuator table entry being processed */
    struct padPort *self;       /* 0x10 points at this port */
    u8 pad14[0x1C];
    u8 *padBuf;                 /* 0x30 controller receive buffer */
    u8 pad34[8];
    u8 *rxBuf;                  /* 0x3C per-port receive work buffer */
    u8 *txBuf;                  /* 0x40 per-port transmit work buffer */
    u8 pad44[0x19];
    u8 actMap[6];               /* 0x5D actuator slot map */
    u8 pad63[0x8D];
} padPort;

extern s32 gPadDirectInitFlag;
extern s32 gPadDirectActiveFlag;
extern void *gPadPortTable;
extern void *D_800C3958;
extern void *D_800C395C;
extern void *D_800C3960;
extern void *D_800C3964;
extern void *D_800C3968;
extern void *D_800C396C;
extern void *D_800C397C;
extern u8 gPadRxBuf[];
extern u8 gPadTxBuf[];
extern padPort gPadPorts[];

void padInstallDriver(void);
void memClearBytes(void *, s32);
void padInitDone(void);

/**
 * Initialises both direct-connected pad ports: clears the pad state, installs
 * the pad driver callback functions, wipes the port table and gives each port
 * its controller buffer, per-port work buffers and a 0xFF-filled actuator map.
 * Called once from initSystem with the two controller buffers from the global
 * work area.
 */
void padInitDirect(u8 *pad1, u8 *pad2)
{
    s32 portIndex;
    padPort *port;

    gPadDirectInitFlag = 0;
    gPadDirectActiveFlag = 0;
    padInstallDriver();
    gPadPortTable = (void *)gPadPorts;
    D_800C3958 = (void *)padGetStatus;
    D_800C395C = (void *)padSendCommand;
    D_800C3960 = (void *)padSetMode;
    D_800C3964 = (void *)updatePadActuators;
    D_800C3968 = (void *)padReadPort;
    D_800C396C = (void *)padWritePort;
    D_800C397C = (void *)padPollPort;
    memClearBytes((void *)gPadPorts, 0x1E0);
    gPadPorts[0].padBuf = pad1;
    gPadPorts[1].padBuf = pad2;
    for (portIndex = 0, port = gPadPorts; portIndex < 2; ++portIndex, ++port) {
        int slotIndex;
        u8 *slot;
        port->actEntry = NULL;
        port->self = port;
        port->padBuf[0] = 0xFF;
        port->padBuf[1] = 0;
        port->rxBuf = &gPadRxBuf[portIndex * 0x23];
        port->txBuf = &gPadTxBuf[portIndex * 0x23];
        slot = port->actMap;
        for (slotIndex = 0; slotIndex < 6; ++slotIndex) {
            *slot++ = 0xFF;
        }
    }
    padInitDone();
    gPadDirectInitFlag = 1;
    empty_barrier();
}
