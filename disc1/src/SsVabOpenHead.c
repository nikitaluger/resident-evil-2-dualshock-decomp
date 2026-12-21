/* draft from the matched look-alike SsVabOpenHeadSticky (100% similar), tried by autopilot */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 svmVabOpen();

/**
 * Opens a VAB sound bank at a caller-chosen SPU address: forwards the bank address, VAB id and address
 * to svmVabOpen in mode 1 (no automatic allocation). Returns the VAB id, or -1 when the bank is
 * invalid or does not fit in SPU RAM.
 */
s16 SsVabOpenHead(s32 addr, s16 vabid, s32 sbaddr) {
    return svmVabOpen(addr, vabid, 1, sbaddr);
}
