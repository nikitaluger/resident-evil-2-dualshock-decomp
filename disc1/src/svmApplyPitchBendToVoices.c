extern s16 gSvSeqSepNo;
extern u8 gSvMaxVoice;
s32 svmVSetUp(s32 arg0, s16 arg1);
s16 svmApplyPitchBend(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4);

/**
 * Sets up the VAB/program for pitch-bend processing, records the current
 * sequence/separator id, then applies the pitch bend to every active voice.
 * Returns the number of voices that were updated.
 */
s32 svmApplyPitchBendToVoices(s16 seqSepNo, s16 vabId, s16 prog, s16 pitchBend) {
    s16 voice;
    s32 count;

    svmVSetUp(vabId, prog);
    gSvSeqSepNo = seqSepNo;
    count = 0;
    for (voice = 0; voice < (s32)gSvMaxVoice; voice++) {
        count += svmApplyPitchBend(voice, seqSepNo, vabId, prog, pitchBend);
    }
    return count;
}
