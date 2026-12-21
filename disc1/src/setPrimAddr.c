/**
 * Sets the 24-bit address field of a GPU primitive tag word, preserving the upper length byte.
 */
void setPrimAddr(s32 *tag, s32 addr) {
    *tag = (*tag & 0xFF000000) | (addr & 0xFFFFFF);
}
