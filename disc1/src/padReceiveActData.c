/* Configuration packet sent by the controller; bytes 3-6 carry the counts of
   the act/comb data that follows. */
typedef struct PadConfigPacket {
    u8 pad_0[3];
    u8 idCount;
    u8 exOffs;
    u8 actCount;
    u8 combCount;
} PadConfigPacket;

/* Per-port pad driver work area; only the fields this handler touches are named. */
typedef struct PadConfigPort {
    u8 pad_0[0x3C];
    PadConfigPacket * volatile inBuf;
    u8 pad_40[6];
    u8 state;
    u8 combIndex;
    u8 pad_48[1];
    s8 status;
    u8 pad_4A[0xE3 - 0x4A];
    u8 idCount;
    u8 curExOffs;
    u8 pad_E5[1];
    s16 curExId;
    u8 pad_E8;
    u8 actCount;
    u8 combCount;
    u8 pad_EB[1];
    s32 dataLength;
} PadConfigPort;

s32 padActTableSize(PadConfigPort *port);
void padLoadActInfo(PadConfigPort *port, u8 *data);

/**
 * Default handler for the pad port state machine while the controller's act/comb configuration data is
 * received. In states 2-4 it seeds the table counts from the first packet, latches the 16-bit value
 * built from packet bytes 4-5, then accumulates the length of every block; once the last block has
 * arrived it checks the total against the 0x80-byte act buffer and either flags an error or parses the
 * buffer with padLoadActInfo. Returns 1 when the state needs no further processing.
 */
s32 padReceiveActData(PadConfigPort *port) {
    u8 count;
    u8 state;
    PadConfigPacket *packet;

    state = port->state;
    switch (state) {
    case 2:
        port->idCount = port->inBuf->idCount;
        port->curExOffs = port->inBuf->exOffs;
        port->curExId = 0;
        port->actCount = port->inBuf->actCount;
        port->combCount = port->inBuf->combCount;
        port->dataLength = 0;
        break;
    case 3:
        packet = port->inBuf;
        {
            s32 highByte = packet->exOffs;
            s32 lowByte = packet->actCount;
            port->combIndex = 0;
            port->curExId = (s16)(lowByte + (highByte << 8));
        }
        break;
    case 4:
        port->dataLength += 8 + ((port->inBuf->exOffs + 3) & 0x1FC);
        count = port->combIndex + 1;
        port->combIndex = count;
        if ((u32) (count & 0xFF) < (u8) port->combCount) {
            return 0;
        }
        if (padActTableSize(port) >= 0x81) {
            port->state = 0xFEU;
            port->status = 2;
        } else {
            port->state = 0xFFU;
            padLoadActInfo(port, (u8 *)port + 0x63);
            port->state = 2U;
        }
        return 0;
    default:
        break;
    }
    return 1;
}
