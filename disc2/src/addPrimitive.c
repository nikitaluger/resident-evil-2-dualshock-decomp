/* identical to func_8008F918 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Links a GPU primitive into an ordering-table entry by updating the OT/primitive tag pointers.
 */
void addPrimitive(s32 *otEntry, s32 *prim) {
    *prim = (*prim & 0xFF000000) | (*otEntry & 0xFFFFFF);
    *otEntry = (*otEntry & 0xFF000000) | ((s32) prim & 0xFFFFFF);
}
