/* identical to func_8007A4FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned long u_long; typedef unsigned char u_char; typedef void (*sCb)();
typedef struct { sCb noteon, programchange, pitchbend, metaevent; sCb control[13]; sCb ccentry[20]; } _SsFCALL;
extern u8 gSsCallbackTable;
#define SSFCALL (*(_SsFCALL *)&gSsCallbackTable)
extern s32 g_seqTrackMask;
extern char D_80011E20[];
extern void biosPrintf();
extern s16 initSeqTrack();
extern void seqTriggerNoteEvent();
extern void seqTrackSetProgram();
extern void seqSetTempo();
extern void seqHandlePitchBend();
extern void ssSeqHandleEvent();
extern void seqChannelReadEvent();
extern void seqTrackSetMainVol();
extern void seqTrackSetPanPot();
extern void seqTrackSetVoice();
extern void seqTrackSetDamper();
extern void seqHandleNrpn1();
extern void seqHandleNrpn2();
extern void seqTrackSetRpn1();
extern void seqTrackSetRpn2();
extern void seqTrackResetAllControllers();
extern void seqSetTonePrio();
extern void setSvmToneAttrReverb();
extern void seqSetToneLimitL();
extern void seqSetToneLimitH();
extern void seqSetAdsrArLin();
extern void seqSetAdsrArExp();
extern void svmSetToneDecayRate();
extern void svmSetToneSustainLevel();
extern void seqSetAdsrSustainRateLin();
extern void seqSetAdsrSustainRateExp();
extern void seqSetAdsrReleaseRateLin();
extern void seqSetAdsrReleaseRateExp();
extern void svmUpdateToneAtr();
extern void svmSetToneVibTime();
extern void svmSetTonePortaDepth();
extern void seqSetReverbType();
extern void seqSetReverbDepth();
extern void seqSetEchoFeedback();
extern void seqSetEchoDelay();
extern void seqSetDelay();
extern void handleDataEntry();
extern void seqTrackSetReverbAndDelta();
#define CC_NUMBER 0
#define CC_BANKCHANGE 1
#define CC_DATAENTRY 2
#define CC_MAINVOL 3
#define CC_PANPOT 4
#define CC_EXPRESSION 5
#define CC_DAMPER 6
#define CC_NRPN1 7
#define CC_NRPN2 8
#define CC_RPN1 9
#define CC_RPN2 10
#define CC_EXTERNAL 11
#define CC_RESETALL 12
#define DE_PRIORITY 0
#define DE_MODE 1
#define DE_LIMITL 2
#define DE_LIMITH 3
#define DE_ADSR_AR_L 4
#define DE_ADSR_AR_E 5
#define DE_ADSR_DR 6
#define DE_ADSR_SL 7
#define DE_ADSR_SR_L 8
#define DE_ADSR_SR_E 9
#define DE_ADSR_RR_L 10
#define DE_ADSR_RR_E 11
#define DE_ADSR_SR 12
#define DE_VIB_TIME 13
#define DE_PORTA_DEPTH 14
#define DE_REV_TYPE 15
#define DE_REV_DEPTH 16
#define DE_ECHO_FB 17
#define DE_ECHO_DELAY 18
#define DE_DELAY 19


/**
 * Opens a sequence track for sequence data addr on VAB vab_id: finds a free track bit, marks it used,
 * initializes the track, and installs the libsnd MIDI callback table (note-on, program change, pitch
 * bend, control change, data entry). Returns the track number, or -1 when no sequence data can be
 * opened.
 */
s16 SsSeqOpen(u_long* addr, short vab_id) {
    short bitIndex;
    short trackNo;
    short initResult;
    unsigned char found;
    u8* seqData;

    trackNo = 0;
    seqData = (u8*)addr;
    if (g_seqTrackMask == -1) {
        biosPrintf(D_80011E20);
        return -1;
    }
    bitIndex = 0;
    found = 0;
    while (!found) {
        if ((g_seqTrackMask & (1 << bitIndex)) == 0U) {
            trackNo = bitIndex;
            found = 1;
        }
        bitIndex++;
    }
    g_seqTrackMask |= 1 << trackNo;
    initResult = initSeqTrack(trackNo, vab_id, seqData);
    SSFCALL.noteon = (sCb)seqTriggerNoteEvent;
    SSFCALL.programchange = (sCb)seqTrackSetProgram;
    SSFCALL.metaevent = (sCb)seqSetTempo;
    SSFCALL.pitchbend = (sCb)seqHandlePitchBend;
    SSFCALL.control[CC_NUMBER] = (sCb)ssSeqHandleEvent;
    SSFCALL.control[CC_BANKCHANGE] = (sCb)seqChannelReadEvent;
    SSFCALL.control[CC_MAINVOL] = (sCb)seqTrackSetMainVol;
    SSFCALL.control[CC_PANPOT] = (sCb)seqTrackSetPanPot;
    SSFCALL.control[CC_EXPRESSION] = (sCb)seqTrackSetVoice;
    SSFCALL.control[CC_DAMPER] = (sCb)seqTrackSetDamper;
    SSFCALL.control[CC_NRPN1] = (sCb)seqHandleNrpn1;
    SSFCALL.control[CC_NRPN2] = (sCb)seqHandleNrpn2;
    SSFCALL.control[CC_RPN1] = (sCb)seqTrackSetRpn1;
    SSFCALL.control[CC_RPN2] = (sCb)seqTrackSetRpn2;
    SSFCALL.control[CC_EXTERNAL] = (sCb)seqTrackSetReverbAndDelta;
    SSFCALL.control[CC_RESETALL] = (sCb)seqTrackResetAllControllers;
    SSFCALL.control[CC_DATAENTRY] = (sCb)handleDataEntry;
    SSFCALL.ccentry[DE_PRIORITY] = (sCb)seqSetTonePrio;
    SSFCALL.ccentry[DE_MODE] = (sCb)setSvmToneAttrReverb;
    SSFCALL.ccentry[DE_LIMITL] = (sCb)seqSetToneLimitL;
    SSFCALL.ccentry[DE_LIMITH] = (sCb)seqSetToneLimitH;
    SSFCALL.ccentry[DE_ADSR_AR_L] = (sCb)seqSetAdsrArLin;
    SSFCALL.ccentry[DE_ADSR_AR_E] = (sCb)seqSetAdsrArExp;
    SSFCALL.ccentry[DE_ADSR_DR] = (sCb)svmSetToneDecayRate;
    SSFCALL.ccentry[DE_ADSR_SL] = (sCb)svmSetToneSustainLevel;
    SSFCALL.ccentry[DE_ADSR_SR_L] = (sCb)seqSetAdsrSustainRateLin;
    SSFCALL.ccentry[DE_ADSR_SR_E] = (sCb)seqSetAdsrSustainRateExp;
    SSFCALL.ccentry[DE_ADSR_RR_L] = (sCb)seqSetAdsrReleaseRateLin;
    SSFCALL.ccentry[DE_ADSR_RR_E] = (sCb)seqSetAdsrReleaseRateExp;
    SSFCALL.ccentry[DE_ADSR_SR] = (sCb)svmUpdateToneAtr;
    SSFCALL.ccentry[DE_VIB_TIME] = (sCb)svmSetToneVibTime;
    SSFCALL.ccentry[DE_PORTA_DEPTH] = (sCb)svmSetTonePortaDepth;
    SSFCALL.ccentry[DE_REV_TYPE] = (sCb)seqSetReverbType;
    SSFCALL.ccentry[DE_REV_DEPTH] = (sCb)seqSetReverbDepth;
    SSFCALL.ccentry[DE_ECHO_FB] = (sCb)seqSetEchoFeedback;
    SSFCALL.ccentry[DE_ECHO_DELAY] = (sCb)seqSetEchoDelay;
    SSFCALL.ccentry[DE_DELAY] = (sCb)seqSetDelay;
    if (initResult == -1) {
        return -1;
    }
    return trackNo;
}
