/* identical to func_8002C7AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 roomWorkEntryForCut();                                /* extern */
extern s32 g_vcutEntry;
extern s8 gCurCutId;

void setupCutAndRoomWork(s8 arg0) {
    gCurCutId = arg0;
    g_vcutEntry = roomWorkEntryForCut();
}
