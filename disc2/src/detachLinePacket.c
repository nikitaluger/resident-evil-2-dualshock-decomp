/* identical to detachLinePacket in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gLinePacketSavedTag;
extern s32 *gLinePacketTagPtr;

/**
 * Detaches the active line-screen GPU packet by restoring its saved tag link.
 */
void detachLinePacket(void) {
    *gLinePacketTagPtr = (*gLinePacketTagPtr & 0xFF000000) | (gLinePacketSavedTag & 0xFFFFFF);
}
