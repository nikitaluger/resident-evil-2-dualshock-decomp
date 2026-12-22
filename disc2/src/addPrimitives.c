/* identical to func_8008F954 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Links a contiguous range of GPU primitives into an ordering-table entry (PSX AddPrims equivalent).
 */
void addPrimitives(s32 *otEntry, s32 firstPrim, s32 *lastPrim) {
    *lastPrim = (*lastPrim & 0xFF000000) | (*otEntry & 0xFFFFFF);
    *otEntry = (*otEntry & 0xFF000000) | (firstPrim & 0xFFFFFF);
}
