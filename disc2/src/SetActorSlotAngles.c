/* identical to func_8007F078 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8007EF8C (matched), with its names changed by decompdecomp */
void ssSetSeqVol(s16, s32, s32, s32);
extern s32 gSeqTrackWork;

/**
 * Sets two angle values on an indexed actor slot entry, or dispatches an angle update when the slot is
 * in active state.
 */
void SetActorSlotAngles(s16 slotGroup, s16 slotIndex, u16 angle1, u16 angle2) {
    s8 *entry;

    entry = (s8 *)*(&gSeqTrackWork + slotGroup) + (slotIndex * 0xB0);
    if (*(s32 *)(entry + 0x98) != 1) {
        *(s16 *)(entry + 0x58) = angle1;
        *(s16 *)(entry + 0x5A) = angle2;
        return;
    }
    ssSetSeqVol((s16)(slotGroup | (slotIndex << 8)), angle1 & 0xFFFF, angle2 & 0xFFFF, 1);
}
