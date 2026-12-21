/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 mojiPrintf();

/* Wraps mojiPrintf: combines attrHi<<4 | attrLo into one attribute value, passes &pArgs as the varargs pointer. */ void mojiPrintBranch(s32 x, s32 y, s32 attrHi, s32 attrLo, s32 pArgs) {
    mojiPrintf(x, y, (attrHi * 0x10) | attrLo, &pArgs);
}
