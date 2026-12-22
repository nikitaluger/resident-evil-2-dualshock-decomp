/* identical to func_8002C7AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 roomWorkEntryForCut();                                /* extern */
extern s32 g_vcutEntry;
extern s8 gCurCutId;

/**
 * Records the current cut id and caches the VCUT entry belonging to that cut in g_vcutEntry, so the
 * trigger scan and camera/door transitions can use it. The cut id reaches roomWorkEntryForCut through
 * the untouched first argument register.
 */
void setupCutAndRoomWork(s8 cutId) {
    gCurCutId = cutId;
    g_vcutEntry = roomWorkEntryForCut();
}
