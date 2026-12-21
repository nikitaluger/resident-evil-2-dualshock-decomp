/* Derives the overall volume and stereo pan from a left/right volume pair and
 * keys on a sound-effect note (SEP voice 0x21) for a VAB program. */
s32 SeVmKeyOn(s32 seqSepNo, s32 vabId, s32 prog, s32 note, s32 voll, s32 volr);

void seqNoteOnPanned(s16 vabId, s16 prog, u16 note, s32 unused, u16 volL, u16 volR) {
    u16 pan;
    u16 volume;
    u32 leftVol;
    u32 rightVol;

    leftVol = volL & 0xFFFF;
    rightVol = volR & 0xFFFF;
    if (leftVol == rightVol) {
        pan = 0x40;
        volume = volL;
    } else if (rightVol < leftVol) {
        volume = volL;
        pan = (s32)(rightVol << 6) / (s32)leftVol;
    } else {
        volume = volR;
        pan = 0x7F - ((s32)(leftVol << 6) / (s32)rightVol);
    }
    SeVmKeyOn(0x21, vabId, prog, note & 0xFFFF, volume & 0xFFFF, pan & 0xFFFF);
}
