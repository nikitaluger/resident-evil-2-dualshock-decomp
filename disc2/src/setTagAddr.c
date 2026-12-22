/* identical to func_8008F990 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Sets the 24-bit address field of a GPU primitive/OT tag word while preserving its upper byte.
 */
void setTagAddr(s32 *tag, s32 addr) {
    *tag = (*tag & 0xFF000000) | (addr & 0xFFFFFF);
}
