extern s32 gSeqTickMode;
extern s32 gSeqManualTick;
extern s32 gSeqTempo;
s32 func_80086B7C(void);

/**
 * Programs the sequencer tick environment from a packed mode value (low 12 bits tick mode, 0x1000
 * manual-tick flag) and selects the matching tempo for the current sound state, returning the
 * tempo/tick value it chose.
 */
s32 seqSetTempoMode(s32 mode) {
    s32 seqMode;
    s32 tempo;

    seqMode = func_80086B7C();
    if (mode & 0x1000) {
        gSeqManualTick = 1;
        gSeqTickMode = mode & 0xFFF;
    } else {
        gSeqManualTick = 0;
        gSeqTickMode = mode;
    }
    if (gSeqTickMode < 6) {
        switch (gSeqTickMode) {
        case 4:
            gSeqTempo = 0x32;
            if (seqMode != 1) {
                gSeqTickMode = 0x32;
                return 5;
            }
            tempo = 5;
            gSeqTickMode = tempo;
            return tempo;
        case 1:
            tempo = 0x3C;
            gSeqTempo = tempo;
            if (seqMode == 0) {
                do { tempo = 5; } while (0);
            }
            gSeqTickMode = tempo;
            return tempo;
        case 3:
            gSeqTempo = 0x78;
            return 0x78;
        case 2:
            gSeqTempo = 0xF0;
            return 0xF0;
        case 5:
            if (seqMode == 0) {
                tempo = 0x3C;
                gSeqTempo = tempo;
                return tempo;
            }
            if (seqMode == 1) {
                tempo = 0x32;
                gSeqTempo = tempo;
                return tempo;
            }
            tempo = 0x3C;
            gSeqTempo = tempo;
            return tempo;
        case 0:
            if (seqMode == 0) {
                tempo = 0x3C;
                gSeqTempo = tempo;
                return tempo;
            }
            if (seqMode == 1) {
                tempo = 0x32;
                gSeqTempo = tempo;
                return tempo;
            }
            tempo = 0x3C;
            gSeqTempo = tempo;
            return tempo;
        default:
            tempo = 0x3C;
            gSeqTempo = tempo;
            return tempo;
        }
    }
    gSeqTempo = gSeqTickMode;
}
