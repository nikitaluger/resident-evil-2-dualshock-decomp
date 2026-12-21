extern volatile u16 *gIntMaskPtr;

/**
 * Sets the PS1 interrupt mask register to the given value and returns the previous mask so callers can
 * restore it.
 */
u16 setIntMask(u16 newMask) {
    u16 previousMask;

    previousMask = *gIntMaskPtr;
    *gIntMaskPtr = newMask;
    return previousMask;
}
