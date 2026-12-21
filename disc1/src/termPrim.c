/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Terminates a GPU primitive tag by setting its 24-bit address field to 0xFFFFFF.
 */
void termPrim(s32 *tag) {
    *tag |= 0xFFFFFF;
}
