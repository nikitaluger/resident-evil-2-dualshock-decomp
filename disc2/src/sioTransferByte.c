typedef struct {
    u8 pad00[0x36];
    u8 unk36;
    u8 pad37[5];
    u8 *recvBuf;        /* 0x3C: buffer the received bytes are stored in */
    u8 *sendByte;       /* 0x40: byte written in the negative-argument path */
    u8 index;           /* 0x44: receive buffer index */
    u8 count;           /* 0x45: number of bytes transferred */
} SioTransfer;

typedef struct {
    vu8 data;           /* 0x00: SIO0 data register */
    u8 pad01[3];
    vu16 stat;          /* 0x04: SIO0 status */
    u8 pad06[8];
    vu16 baud;          /* 0x0E: SIO0 baud rate */
} SioRegs;

extern SioRegs *g_sioRegs;
extern volatile s32 *g_sioStatReg;
extern s32 g_sioTimerStart;
extern s32 g_sioTimeout;
s32 isSioTimeout(void);

/**
 * Exchanges one byte over the SIO0 serial port.  With a negative argument it
 * writes the complement of the argument to the send byte and waits for the port
 * to accept it.  Otherwise it waits for a received byte, programs the baud rate
 * (slower for the first 9 bytes of mode 8 packets), stores the received byte in
 * the receive buffer at the current index and sends the argument.  Returns the
 * received byte, or -20 when the transfer times out.
 */
s32 sioTransferByte(SioTransfer *p, s32 value) {
    s32 received;
    s16 baud;
    s32 mode;

    if (value < 0) {
        received = g_sioRegs->data;
        p->index = 0xFF;
        p->count = 1;
        *p->sendByte = ~value;
        while ((g_sioRegs->stat & 1) == 0) {
        }
        while (isSioTimeout() == 0) {
        }
        g_sioRegs->data = ~value;
    } else {
        baud = 0x88;
        mode = *p->recvBuf;
        if ((mode >> 4) == 8) {
            if (p->index >= 9) {
                baud = 0x22;
            }
        }
        g_sioTimeout = 0x1AE;
        g_sioTimerStart = *(volatile u16 *)0x1F801120;
        while ((g_sioRegs->stat & 2) == 0) {
        }
        received = g_sioRegs->data;
        g_sioRegs->baud = baud;
        while ((*g_sioStatReg & 0x80) == 0) {
            if (isSioTimeout() != 0) {
                return -20;
            }
        }
        g_sioRegs->data = value;
        p->count += 1;
        *(p->recvBuf + p->index) = received;
        p->index += 1;
    }
    return received;
}
