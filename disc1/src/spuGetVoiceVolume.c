extern s32 spuRegs;

/**
 * Reads the left/right volume registers of an SPU voice and converts them to
 * signed 15-bit volumes, folding a set sweep bit back into the magnitude.
 * voice indexes the 0x10-byte voice register block at spuRegs.
 */
void spuGetVoiceVolume(s32 voice, u16 *leftVolume, u16 *rightVolume) {
    u16 right;
    u16 left;
    u32 leftVal;
    u32 rightVal;
    u16 *volReg;

    volReg = (u16 *)((voice * 0x10) + spuRegs);
    left = volReg[0];
    right = volReg[1];
    leftVal = left & 0xFFFF;
    if (leftVal >= 0x4000U) {
        u32 sweepBit = 0x8000;
        *leftVolume = leftVal - sweepBit;
    } else {
        *leftVolume = left;
    }
    rightVal = right & 0xFFFF;
    if (rightVal >= 0x4000U) {
        u32 sweepBit = 0x8000;
        *rightVolume = rightVal - sweepBit;
        return;
    }
    *rightVolume = right;
}
