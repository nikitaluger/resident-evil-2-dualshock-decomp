/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK handleCdCommand(s32, u8 *);                   /* extern */
M2C_UNK cdCommandSequence(s32, u8 *);                   /* extern */
M2C_UNK cdHandleStatusResponse(s32, u8 *);                   /* extern */
M2C_UNK cdDecodeStatus(u8 *);                        /* extern */
extern u8 cdCommandStatusCode;
extern s32 cdControlState;
extern s32 cdCommandBusy;
extern M2C_UNK gCdCommandPending;

/**
 * CD command dispatcher: decodes the status buffer when a command for the current CD status is pending
 * (or command 5 arrives), clears the busy flag, then routes the command to the control (0x1F),
 * sequence (0x20) or status-response handler. Leaves the CD control state at 0x21 when the handler
 * finished synchronously.
 */
void cdCommandHandler(s32 command, u8 *statusBuf) {
    s32 temp_a0;
    s32 commandCode;

    commandCode = command;
    if ((*(&gCdCommandPending + cdCommandStatusCode) != 0) || ((commandCode & 0xFF) == 5)) {
        cdDecodeStatus(statusBuf);
    }
    cdCommandBusy = 0;
    if (*statusBuf & 0x10) {
        commandCode = 5;
    }
    switch (cdControlState) {
    case 0x1F:
        handleCdCommand(commandCode & 0xFF, statusBuf);
        break;
    case 0x20:
        cdCommandSequence(commandCode & 0xFF, statusBuf);
        break;
    default:
        cdHandleStatusResponse(commandCode & 0xFF, statusBuf);
        break;
    }
    if (cdCommandBusy == 0) {
        cdControlState = 0x21;
    }
}
