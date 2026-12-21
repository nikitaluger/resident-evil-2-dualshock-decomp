typedef struct {
    u8 pad00[0x36];
    u8 mode;
    u8 pad37[5];
    u8 *rxBuf;
} PadPortView;

s32 func_80096A24(PadPortView *port, s32 data);
extern s32 (*pPadGetActuatorData)(PadPortView *port, s32 mode);

/**
 * Sends one actuator-data byte for a pad port. For an analog controller
 * (rxBuf[0] high nibble 8) the actuator source is selected by mode == 0, then the
 * byte returned by pPadGetActuatorData is transferred to the port. Returns the
 * transfer result when it is 0x5A, 0, or an error, otherwise -9.
 */
s32 padTransferActuator(PadPortView *port) {
    s32 sourceMode = 0;
    s32 result;

    if ((port->rxBuf[0] >> 4) == 8) {
        sourceMode = port->mode == 0;
    }
    result = func_80096A24(port, pPadGetActuatorData(port, sourceMode) & 0xFF);
    if (result == 0x5A || result == 0 || result < 0) {
        return result;
    }
    return -9;
}
