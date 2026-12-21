extern u8 g_svmMaxVoice;
extern s16 g_svmSeqSepNo;
s32 svmVSetUp(s16 vabId, s16 prog);
s16 svmApplyPitchBend(s16 voice, s16 seqSepNo, s16 vabId, s16 prog, u16 pitchBend);

/**
 * Sets up the voice bank and program, stores the sequence separation number
 * and applies the pitch bend to every active SVM voice, returning how many
 * voices accepted it.
 */
s32 svmApplyPitchBendToVoices(s16 seqSepNo, s16 vabId, s16 prog, s16 pitchBend) {
    s16 voice;
    s32 bentVoices;

    svmVSetUp(vabId, prog);
    g_svmSeqSepNo = seqSepNo;
    bentVoices = 0;
    for (voice = 0; voice < (s32) g_svmMaxVoice; voice++) {
        bentVoices += svmApplyPitchBend(voice, seqSepNo, vabId, prog, pitchBend);
    }
    return bentVoices;
}
