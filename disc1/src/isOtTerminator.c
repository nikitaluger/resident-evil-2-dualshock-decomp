/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Returns true when the 24-bit address field of an OT/primitive tag is the 0xFFFFFF list terminator.
 */
s32 isOtTerminator(s32 *tag) {
    return (*tag & 0xFFFFFF) == 0xFFFFFF;
}
