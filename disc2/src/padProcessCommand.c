/* identical to func_8009786C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct PadControl PadControl;

s32 padExecCommand(PadControl *arg0, s32 arg1);
extern s32 (*gPadSetMode)(PadControl *arg0, s32 arg1);

/**
 * Processes one pad command: if the command buffer's mode nibble is 8 (digital
 * mode) and the mode flag is clear, it requests digital mode via gPadSetMode,
 * then sends the command through padExecCommand. Returns the command result
 * unchanged when it is 0x5A, 0, or negative, otherwise -9.
 */
s32 padProcessCommand(PadControl *arg0) {
    s32 var_a1 = 0;
    s32 result;

    if ((arg0->cmdPtr[0] >> 4) == 8) {
        var_a1 = arg0->modeFlg == 0;
    }
    result = padExecCommand(arg0, gPadSetMode(arg0, var_a1) & 0xFF);
    if (result == 0x5A || result == 0 || result < 0) {
        return result;
    }
    return -9;
}
