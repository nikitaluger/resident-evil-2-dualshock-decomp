static __inline__ int __repair_inline(s32 a, s32 b) { return a > b; }
extern u16 gSpuVoiceRegInitTable;
extern u16 gSpuCtrlInitTable;
extern s32 gSoundEventFlag;
extern s32 gSsSeqOpenFlag;
extern s32 gSeqTempo;
extern s32 gSeqNrpnHandler;
void initSpuVoices(s32 arg0, s32 arg1, u16 *arg2, u16 *arg3);

/**
 * Initializes SPU voice/control hardware registers from default tables, clears per-sequence NRPN
 * handler slots, and resets sequencer tempo and sound flags.
 */
void initSpuAndSeqState(void) {
    s32 voiceIdx;
    s32 ctrlIdx;
    s32 slotIdx;
s32 __repair_phase_var_a1;
    s32 *nrpnPtr;
    
    s32 *var_v0;
    register s32 seqIdx;
    s32 unusedVoiceIdx;
    u16 *voiceRegPtr;
    u16 *ctrlRegPtr;
    u16 *voiceInitTable;
    u16 *voiceInitSrc;
    u16 *ctrlSrc;
    u16 voiceVal;
    u16 ctrlVal;

    voiceRegPtr = (u16 *)0x1F801C00;
    voiceIdx = 0;
    voiceInitTable = &gSpuVoiceRegInitTable;
    do {
        __repair_phase_var_a1 = 0;
        voiceInitSrc = voiceInitTable;
loop_2:
        voiceVal = *voiceInitSrc;
        voiceInitSrc += 1;
        __repair_phase_var_a1 += 1;
        *voiceRegPtr = voiceVal;
        voiceRegPtr += 1;
        if (__repair_inline(8, __repair_phase_var_a1)) {
            goto loop_2;
        }
        voiceIdx += 1;
    } while (__repair_inline(0x18, voiceIdx));
    ctrlRegPtr = (u16 *)0x1F801D80;
    ctrlIdx = 0;
    ctrlSrc = &gSpuCtrlInitTable;
    do {
        ctrlVal = *ctrlSrc;
        ctrlSrc += 1;
        ctrlIdx += 1;
        *ctrlRegPtr = ctrlVal;
        ctrlRegPtr += 1;
    } while (__repair_inline(0x10, ctrlIdx));
    initSpuVoices(0x18, __repair_phase_var_a1, ctrlRegPtr, voiceInitTable);
    seqIdx = 0;
    do { do { do { nrpnPtr = &gSeqNrpnHandler; } while (0); } while (0); } while (0);
    do {
        slotIdx = 0xF;
        do {
            nrpnPtr[slotIdx] = 0;
            slotIdx -= 1;
        } while (slotIdx >= 0);
        seqIdx += 1;
        do { do { do { nrpnPtr += 16; } while (0); } while (0); } while (0);
    } while (__repair_inline(0x20, seqIdx));
    gSeqTempo = 0x3C;
    gSeqTempo = gSeqTempo;
    gSsSeqOpenFlag = 0;
    gSoundEventFlag = 0;
}
