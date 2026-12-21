/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Builds a 16-colour CLUT address from VRAM X/Y coordinates (y << 6 | (x >> 4) & 0x3F). */ s32 getClut(s32 x, s32 y) {
    return ((y << 6) | ((x >> 4) & 0x3F)) & 0xFFFF;
}
