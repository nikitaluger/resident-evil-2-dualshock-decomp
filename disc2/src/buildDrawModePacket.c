/* identical to func_8008FBF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Builds a two-word GPU packet that sets the draw mode: the tag is given a length of one word, and the
 * command word carries the GP0(0xE1) code with the texture-page/mode bits, plus the dither (0x200) and
 * draw-to-display (0x400) enables.
 */
void buildDrawModePacket(void *packet, s32 dfe, s32 dither, s32 modeBits) {
    *(s8 *)((s8 *)packet + 3) = 1;
    *(s32 *)((s8 *)packet + 4) = 0xE1000000 | (dither ? 0x200 : 0) | (dfe ? 0x400 : 0) | (modeBits & 0x9FF);
}
