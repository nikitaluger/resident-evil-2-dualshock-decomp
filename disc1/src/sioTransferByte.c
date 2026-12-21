typedef struct {
    u8 pad00[0x36];
    u8 unk36;
    u8 pad37[5];
    u8 *buf;        /* transfer buffer; buf[0] also selects the baud rate */
    u8 *outPtr;     /* byte output for the receive/reset path */
    u8 bufIndex;    /* current position in buf */
    u8 unk45;
} SioWork;

typedef struct {
    vu8 data;       /* JOY_DATA */
    u8 pad01[3];
    vu16 stat;      /* JOY_STAT */
    u8 pad06[8];
    vu16 baud;      /* JOY_BAUD */
} Sio0Regs;

extern Sio0Regs *gSio0Regs;
extern volatile s32 *gIrqRegs;
extern s32 gSioTimerStart;
extern s32 gSioTimeout;
s32 sioTimeoutElapsed(void);

/**
 * sioTransferByte: exchanges one byte over SIO0 (controller/memory-card port).
 * A non-negative byte is sent and the previously received byte is returned,
 * with the baud rate picked from the transfer buffer and a Timer 2 timeout;
 * a negative byte sends its complement and resets the receive state.
 */
s32 sioTransferByte(SioWork *work, s32 data) {
    s32 received;
    s16 baud;
    s32 mode;

    if (data < 0) {
        received = gSio0Regs->data;
        work->bufIndex = 0xFF;
        work->unk45 = 1;
        *work->outPtr = ~data;
        while ((gSio0Regs->stat & 1) == 0) {
        }
        while (sioTimeoutElapsed() == 0) {
        }
        gSio0Regs->data = ~data;
    } else {
        baud = 0x88;
        mode = *work->buf;
        if ((mode >> 4) == 8) {
            if (work->bufIndex >= 9) {
                baud = 0x22;
            }
        }
        gSioTimeout = 0x1AE;
        gSioTimerStart = *(volatile u16 *)0x1F801120;
        while ((gSio0Regs->stat & 2) == 0) {
        }
        received = gSio0Regs->data;
        gSio0Regs->baud = baud;
        while ((*gIrqRegs & 0x80) == 0) {
            if (sioTimeoutElapsed() != 0) {
                return -20;
            }
        }
        gSio0Regs->data = data;
        work->unk45 += 1;
        *(work->buf + work->bufIndex) = received;
        work->bufIndex += 1;
    }
    return received;
}
