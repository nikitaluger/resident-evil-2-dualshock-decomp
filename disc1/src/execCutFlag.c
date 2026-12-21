extern s32 gGameStatusFlags[];

/**
 * Cut-status opcode: the command operand (byte 1) selects whether the cut-change
 * status bit in gGameStatusFlags is cleared (operand 1) or set. Advances the script
 * pointer past the two-byte command and returns 1 to keep dispatching.
 */
u32 execCutFlag(SceCmdStream *pSce) {
    if (pSce->Data[1] == 1) {
        gGameStatusFlags[0] &= ~0x100;
    } else {
        gGameStatusFlags[0] |= 0x100;
    }
    pSce->Data += 2;
    return 1;
}
