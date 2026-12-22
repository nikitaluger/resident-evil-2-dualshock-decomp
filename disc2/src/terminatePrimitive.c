/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Marks a GPU primitive/tag word as the end of its linked list by setting its lower 24-bit address
 * field to 0xFFFFFF.
 */
void terminatePrimitive(s32 *tag) {
    *tag |= 0xFFFFFF;
}
