/* identical to func_8002FA00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 formatMojiText();

/**
 * Formats message text by packing the attribute as (attrHi * 0x10) | attrLo and forwarding to
 * formatMojiText with the format string/argument pointer.
 */
void formatMojiTextPacked(s32 x, s32 y, s32 attrHi, s32 attrLo, s32 fmt) {
    formatMojiText(x, y, (attrHi * 0x10) | attrLo, &fmt);
}
