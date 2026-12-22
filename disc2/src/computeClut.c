/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Builds a PS1 CLUT (palette) identifier from VRAM coordinates: the 6-bit palette row index comes from
 * x/16 and the 9-bit vertical position from y. Returns (y << 6 | (x >> 4)) truncated to 16 bits, as
 * stored in primitive tpage/clut fields.
 */
s32 computeClut(s32 x, s32 y) {
    return ((y << 6) | ((x >> 4) & 0x3F)) & 0xFFFF;
}
