/* identical to func_8007EE20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSndSeqTickEnv;
extern s32 gSsEndLock;
extern s32 gSeqTickRate;
s32 getVideoMode(void);

/**
 * Selects the sound-sequencer tick source from a mode code: stores the mode (and whether the game set
 * it explicitly, bit 0x1000) in the SEQ tick environment, then programs the sequencer tick rate
 * gSeqTickRate for it. Modes 0-5 are timer sources (VSync/120 Hz/240 Hz, with the rate adjusted for
 * the video mode), anything larger is used as the tempo itself.
 */
s32 setSeqTickMode(s32 mode) {
    s32 rateMode;
    s32 rate;

    rateMode = getVideoMode();
    if (mode & 0x1000) {
        gSsEndLock = 1;
        gSndSeqTickEnv = mode & 0xFFF;
    } else {
        gSsEndLock = 0;
        gSndSeqTickEnv = mode;
    }
    if (gSndSeqTickEnv < 6) {
        switch (gSndSeqTickEnv) {
        case 4:
            gSeqTickRate = 0x32;
            if (rateMode != 1) {
                gSndSeqTickEnv = 0x32;
                return 5;
            }
            rate = 5;
            gSndSeqTickEnv = rate;
            return rate;
        case 1:
            rate = 0x3C;
            gSeqTickRate = rate;
            if (rateMode == 0) {
                do { rate = 5; } while (0);
            }
            gSndSeqTickEnv = rate;
            return rate;
        case 3:
            gSeqTickRate = 0x78;
            return 0x78;
        case 2:
            gSeqTickRate = 0xF0;
            return 0xF0;
        case 5:
            if (rateMode == 0) {
                rate = 0x3C;
                gSeqTickRate = rate;
                return rate;
            }
            if (rateMode == 1) {
                rate = 0x32;
                gSeqTickRate = rate;
                return rate;
            }
            rate = 0x3C;
            gSeqTickRate = rate;
            return rate;
        case 0:
            if (rateMode == 0) {
                rate = 0x3C;
                gSeqTickRate = rate;
                return rate;
            }
            if (rateMode == 1) {
                rate = 0x32;
                gSeqTickRate = rate;
                return rate;
            }
            rate = 0x3C;
            gSeqTickRate = rate;
            return rate;
        default:
            rate = 0x3C;
            gSeqTickRate = rate;
            return rate;
        }
    }
    gSeqTickRate = gSndSeqTickEnv;
}
