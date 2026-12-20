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

extern s32 D_800C3990;
extern s32 D_800C39A4;
extern void *D_800C3958;
extern void *D_800C395C;
extern void *D_800C3960;
extern void *D_800C3964;
extern void *D_800C3968;
extern void *D_800C396C;
extern void *D_800C397C;
extern void *D_800C398C;
extern u8 D_800C4090[];
extern u8 D_800C40D8[];
extern padPort D_800C4120[2];
extern void func_8009828C(void);
extern void func_8009881C(void *, s32);
extern void func_80096204(void);
extern void func_80097DF4(void);
extern void func_80097D8C(void);
extern void func_80097EF8(void);
extern void func_80097FB4(void);
extern void func_80098230(void);
extern void func_80098268(void);
extern void func_80097EE8(void);

/**
 * Initialises both direct-connected pad ports: clears the pad state, installs
 * the pad driver callback functions, wipes the port table and gives each port
 * its controller buffer, per-port work buffers and a 0xFF-filled actuator map.
 * Called once from initSystem with the two controller buffers from the global
 * work area.
 */
void func_80097C2C(u8 *pad1, u8 *pad2)
{
    s32 portIndex;
    padPort *port;

    D_800C3990 = 0;
    D_800C39A4 = 0;
    func_8009828C();
    D_800C398C = (void *)D_800C4120;
    D_800C3958 = (void *)func_80097DF4;
    D_800C395C = (void *)func_80097D8C;
    D_800C3960 = (void *)func_80097EF8;
    D_800C3964 = (void *)func_80097FB4;
    D_800C3968 = (void *)func_80098230;
    D_800C396C = (void *)func_80098268;
    D_800C397C = (void *)func_80097EE8;
    func_8009881C((void *)D_800C4120, 0x1E0);
    D_800C4120[0].padBuf = pad1;
    D_800C4120[1].padBuf = pad2;
    for (portIndex = 0, port = D_800C4120; portIndex < 2; ++portIndex, ++port) {
        int slotIndex;
        u8 *slot;
        port->actEntry = NULL;
        port->self = port;
        port->padBuf[0] = 0xFF;
        port->padBuf[1] = 0;
        port->rxBuf = &D_800C4090[portIndex * 0x23];
        port->txBuf = &D_800C40D8[portIndex * 0x23];
        slot = port->actMap;
        for (slotIndex = 0; slotIndex < 6; ++slotIndex) {
            *slot++ = 0xFF;
        }
    }
    func_80096204();
    D_800C3990 = 1;
    empty_barrier();
}
