extern s32 cdMode;
extern s32 cdPhase[];
extern s32 cdSubPhase;
extern s32 cdCmdTimeout;
extern s32 cdCmdCount;

/**
 * Advances the CD command handshake after a drive status report: walks the main phase (0xC/0xD/0xE)
 * and command step (0x15-0x18), waits for the drive to report ready (status bit 0x10 clear, bit 2 set)
 * or gives up after 0x12D polls, and returns the CD mode to idle (1) when the sequence completes.
 */
void cdCommandSequence(s32 arg0, u8 *arg1) {
    s32 restartPhase = 0xC;
    s32 retry;
    s32 *phase = cdPhase;

    if (phase[0] == restartPhase) {
        phase[0] = 0xD;
    }
join_0:
    if ((arg0 & 0xFF) == 2) {
        if (phase[0] == 0xD) {
            if (!(*arg1 & 0x10)) {
                cdMode = 2;
                phase[0] = 0xE;
                cdSubPhase = 0x15;
                cdCmdCount += 1;
            }
        } else if (phase[0] == 0xE) {
            if (phase[1] == 0x15) {
                if (!(*arg1 & 0x10)) {
                    cdMode = 2;
                    phase[0] = 0xE;
                    phase[1] = 0x16;
                    cdCmdTimeout = 0;
                }
            } else if (phase[1] == 0x16) {
                if (*arg1 & 2) {
                    cdMode = 2;
                    phase[0] = 0xE;
                    phase[1] = 0x17;
                } else if (cdCmdTimeout >= 0x12D) {
                    cdMode = 3;
                }
            } else if (phase[1] == 0x17) {
                cdMode = 2;
                phase[0] = 0xE;
                phase[1] = 0x18;
            } else if (phase[1] == 0x18) {
                if (*arg1 == 2) {
                    cdMode = 1;
                    phase[0] = 0xB;
                }
            }
        }
    } else if (*arg1 & 0x10) {
        cdMode = 2;
        phase[0] = restartPhase;
    }
    do { retry = 0; } while (0); if (retry) goto join_0;
}
