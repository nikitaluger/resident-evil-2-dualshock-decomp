/* identical to func_8007A344 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
static __inline__ int __repair_inline(s32 a, s32 b) { return a > b; }
extern u16 gSpuVoiceInitData;
extern u16 gSpuCtrlInitData;
extern s32 gSeqUpdating;
extern s32 g_seqTrackMask;
extern s32 gSeqTickRate;
extern s32 gSeqNrpnHandlers;
void initSpuVoices(s32 arg0, s32 arg1, u16 *arg2, u16 *arg3);

/**
 * Resets the sound system: loads the SPU voice and control register defaults, initializes the voice
 * registers, clears the sequencer work area, and resets the sequencer tick rate, track mask and update
 * flag.
 */
void initSpuAndSeqState(void) {
    s32 voiceIndex;
    s32 ctrlIndex;
    s32 wordIndex;
s32 __repair_phase_var_a1;
    s32 *pSeqWork;
    
    s32 *var_v0;
    register s32 blockIndex;
    s32 var_a0_3;
    u16 *pSpuReg;
    u16 *pSpuCtrlReg;
    u16 *pVoiceInit;
    u16 *pVoiceSrc;
    u16 *pCtrlSrc;
    u16 voiceReg;
    u16 ctrlReg;

    pSpuReg = (u16 *)0x1F801C00;
    voiceIndex = 0;
    pVoiceInit = &gSpuVoiceInitData;
    do {
        __repair_phase_var_a1 = 0;
        pVoiceSrc = pVoiceInit;
loop_2:
        voiceReg = *pVoiceSrc;
        pVoiceSrc += 1;
        __repair_phase_var_a1 += 1;
        *pSpuReg = voiceReg;
        pSpuReg += 1;
        if (__repair_inline(8, __repair_phase_var_a1)) {
            goto loop_2;
        }
        voiceIndex += 1;
    } while (__repair_inline(0x18, voiceIndex));
    pSpuCtrlReg = (u16 *)0x1F801D80;
    ctrlIndex = 0;
    pCtrlSrc = &gSpuCtrlInitData;
    do {
        ctrlReg = *pCtrlSrc;
        pCtrlSrc += 1;
        ctrlIndex += 1;
        *pSpuCtrlReg = ctrlReg;
        pSpuCtrlReg += 1;
    } while (__repair_inline(0x10, ctrlIndex));
    initSpuVoices(0x18, __repair_phase_var_a1, pSpuCtrlReg, pVoiceInit);
    blockIndex = 0;
    do { do { do { pSeqWork = &gSeqNrpnHandlers; } while (0); } while (0); } while (0);
    do {
        wordIndex = 0xF;
        do {
            pSeqWork[wordIndex] = 0;
            wordIndex -= 1;
        } while (wordIndex >= 0);
        blockIndex += 1;
        do { do { do { pSeqWork += 16; } while (0); } while (0); } while (0);
    } while (__repair_inline(0x20, blockIndex));
    gSeqTickRate = 0x3C;
    gSeqTickRate = gSeqTickRate;
    g_seqTrackMask = 0;
    gSeqUpdating = 0;
}
