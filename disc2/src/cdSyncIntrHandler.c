/* identical to func_8008B5EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK cdProcessIntrResult(s32, u8 *);                   /* extern */
M2C_UNK cdHandleResult(s32, u8 *);                   /* extern */
M2C_UNK cdProcessDefaultIntr(s32, u8 *);                   /* extern */
M2C_UNK cdStoreResultStatus(u8 *);                        /* extern */
extern u8 g_cdCommand;
extern s32 cdIntrMode;
extern s32 g_cdCommandBusy;
extern M2C_UNK cdCommandResultFlags;

/**
 * CD sync interrupt callback: stores the drive status from the interrupt result, clears the
 * command-busy flag, and dispatches the interrupt to the handler selected by cdIntrMode. A shell-open
 * result is treated as a command-complete interrupt. When no command is busy the driver returns to
 * idle mode.
 */
void cdSyncIntrHandler(s32 intr, u8 *result) {
    s32 temp_a0;
    s32 intrCode;

    intrCode = intr;
    if ((*(&cdCommandResultFlags + g_cdCommand) != 0) || ((intrCode & 0xFF) == 5)) {
        cdStoreResultStatus(result);
    }
    g_cdCommandBusy = 0;
    if (*result & 0x10) {
        intrCode = 5;
    }
    switch (cdIntrMode) {
    case 0x1F:
        cdProcessIntrResult(intrCode & 0xFF, result);
        break;
    case 0x20:
        cdHandleResult(intrCode & 0xFF, result);
        break;
    default:
        cdProcessDefaultIntr(intrCode & 0xFF, result);
        break;
    }
    if (g_cdCommandBusy == 0) {
        cdIntrMode = 0x21;
    }
}
