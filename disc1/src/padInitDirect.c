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

extern s32 D_800C39D4;
extern s32 D_800C39E8;
extern void *D_800C399C;
extern void *pPadResetSlot;
extern void *pPadGetActuatorData;
extern void *D_800C39A8;
extern void *D_800C39AC;
extern void *getPadPort;
extern void *D_800C39C0;
extern void *pPadPorts;
extern u8 D_800C40D8[];
extern u8 D_800C4120[];
extern padPort padPorts[2];
extern void func_800982D4(void);
extern void func_80098864(void *, s32);
extern void initPadCallbackTable(void);
extern void initPadPorts(void);
extern void padResetSlot(void);
extern void padGetActuatorData(void);
extern void updatePadActuators(void);
extern void padGetPortId(void);
extern void padGetPort(void);
extern void padConsumeField36(void);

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

    D_800C39D4 = 0;
    D_800C39E8 = 0;
    func_800982D4();
    pPadPorts = (void *)padPorts;
    D_800C399C = (void *)initPadPorts;
    pPadResetSlot = (void *)padResetSlot;
    pPadGetActuatorData = (void *)padGetActuatorData;
    D_800C39A8 = (void *)updatePadActuators;
    D_800C39AC = (void *)padGetPortId;
    getPadPort = (void *)padGetPort;
    D_800C39C0 = (void *)padConsumeField36;
    func_80098864((void *)padPorts, 0x1E0);
    padPorts[0].padBuf = pad1;
    padPorts[1].padBuf = pad2;
    for (portIndex = 0, port = padPorts; portIndex < 2; ++portIndex, ++port) {
        int slotIndex;
        u8 *slot;
        port->actEntry = NULL;
        port->self = port;
        port->padBuf[0] = 0xFF;
        port->padBuf[1] = 0;
        port->rxBuf = &D_800C40D8[portIndex * 0x23];
        port->txBuf = &D_800C4120[portIndex * 0x23];
        slot = port->actMap;
        for (slotIndex = 0; slotIndex < 6; ++slotIndex) {
            *slot++ = 0xFF;
        }
    }
    initPadCallbackTable();
    D_800C39D4 = 1;
    empty_barrier();
}
