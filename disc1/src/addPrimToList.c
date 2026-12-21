/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Links the primitive packet prim into ordering-table slot ot, chaining it in front of the current
 * entry. Only the low 24 tag address bits are rewritten; the length byte is kept.
 */
void addPrimToList(s32 *ot, s32 *prim) {
    *prim = (*prim & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((s32) prim & 0xFFFFFF);
}
