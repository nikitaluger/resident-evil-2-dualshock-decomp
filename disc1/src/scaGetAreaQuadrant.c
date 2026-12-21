/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Returns a quadrant bitmask for point (x,z) relative to an SCA area rect: bit0 = right of areaX, bit1 = below areaZ. */ s32 scaGetAreaQuadrant(s32 x, s32 z, s32 areaX, s32 areaZ) {
    return (1 << ((u32) (x - areaX) >> 0x1F)) << (((u32) (z - areaZ) >> 0x1E) & 2);
}
