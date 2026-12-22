/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Converts a message-text character index (masked to its low byte) into the font/tile code written to
 * the message grid, adding the 0x3F base. updateMessageInput uses it to decode stored message bytes
 * before handing them to putConsoleChar.
 */
s32 charIndexToCode(s32 charIndex) {
    return (charIndex & 0xFF) + 0x3F;
}
