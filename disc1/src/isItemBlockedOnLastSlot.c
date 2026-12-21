/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Returns nonzero for item IDs 0x0E-0x12, which are blocked from pickup when only one inventory slot
 * remains (item 0x13 is exempt).
 */
s32 isItemBlockedOnLastSlot(s32 itemId) {
    if (itemId != 0x13) {
        return (u32) (itemId - 0xE) < 6U;
    }
    return 0;
}
