/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Chains the primitive tag at prim in front of ordering-table slot ot, then stores primAddr as the
 * slot's new head. Only the low 24 address bits of each tag word are rewritten; the top length byte is
 * preserved.
 */
void addPrimTagToList(s32 *ot, s32 primAddr, s32 *prim) {
    *prim = (*prim & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | (primAddr & 0xFFFFFF);
}
