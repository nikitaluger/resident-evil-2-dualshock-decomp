/* identical to func_8004C198 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Returns a quadrant bitmask for point (x,z) relative to center (cx,cz), used to cull SCA collision
 * areas by side.
 */
s32 scaGetAreaQuadrant(s32 x, s32 z, s32 cx, s32 cz) {
    return (1 << ((u32) (x - cx) >> 0x1F)) << (((u32) (z - cz) >> 0x1E) & 2);
}
