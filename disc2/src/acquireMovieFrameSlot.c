/* identical to func_80088D80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gMovieCurSlot;
extern s32 gMovieReleaseFlag;
extern s32 gMovieSlotStatus;
extern s32 gMovieFrameBaseSlot;

/* Acquires a free FMV movie frame slot: wraps the slot index when the current slot is busy, marks the slot acquired (status 4), and returns the frame-data pointer and slot pointer; returns 0 on success, 1 when no slot is free. */ s32 acquireMovieFrameSlot(s32 *frameDataOut, u16 **slotOut) {
    volatile u16 *status;

    status = gMovieSlotStatus + (gMovieCurSlot << 5);
    if (*status == 1) {
        gMovieCurSlot = 0;
        if (gMovieReleaseFlag != 0) {
            *status = 0;
        }
        status = gMovieSlotStatus + (gMovieCurSlot << 5);
    }
    if (*status == 2) {
        *status = 4;
        *frameDataOut = gMovieSlotStatus + (gMovieFrameBaseSlot << 5) + (gMovieCurSlot * 0x7E0);
        *slotOut = (u16 *)status;
        return 0;
    }
    return 1;
}
