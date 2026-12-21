typedef unsigned long u_long; typedef unsigned char u_char; typedef void (*sCb)();
typedef struct { sCb noteon, programchange, pitchbend, metaevent; sCb control[13]; sCb ccentry[20]; } _SsFCALL;
extern u8 gSsFCALL;
#define SSFCALL (*(_SsFCALL *)&gSsFCALL)
extern s32 gSsSeqOpenFlag;
extern char D_80011E20[];
extern void biosA0Printf();
extern s16 initSeqTrack();
extern void seqHandleNoteOn();
extern void seqHandleProgramChange();
extern void seqHandleTempo();
extern void seqHandlePitchBend();
extern void seqHandleControlChange();
extern void seqHandleBankChange();
extern void seqHandleMainVol();
extern void seqHandlePanpot();
extern void seqHandleExpression();
extern void seqHandleDamper();
extern void seqHandleNrpn1();
extern void seqHandleNrpn2();
extern void seqHandleRpn1();
extern void seqHandleRpnLsb();
extern void seqHandleResetAll();
extern void seqHandleDePriority();
extern void seqHandleDeMode();
extern void seqHandleDeLimitL();
extern void seqHandleDeLimitH();
extern void seqHandleDeAdsrArL();
extern void seqHandleDeAdsrArE();
extern void seqHandleDeAdsrDr();
extern void seqHandleDeAdsrSl();
extern void seqHandleDeAdsrSrL();
extern void seqHandleDeAdsrSrE();
extern void seqHandleDeAdsrRrL();
extern void seqHandleDeAdsrRrE();
extern void seqHandleDeAdsrSr();
extern void seqHandleDeVibTime();
extern void seqHandleDePortaDepth();
extern void seqHandleDeRevType();
extern void seqHandleDeRevDepth();
extern void seqHandleDeEchoFb();
extern void seqHandleDeEchoDelay();
extern void seqHandleDeDelay();
extern void SsSeqUpdateToneParam();
extern void seqHandleExternal();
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
 * Opens a SEQ data stream by allocating a free sequence access slot, initializing track state, and
 * installing the SEQ event callback handlers. Returns the access number, or -1 if no slot is available
 * or initialization fails.
 */
s16 SsSeqOpen(u_long* addr, short vab_id) {
    short slot;
    short accessNum;
    short ret;
    unsigned char found;
    u8* seqData;

    accessNum = 0;
    seqData = (u8*)addr;
    if (gSsSeqOpenFlag == -1) {
        biosA0Printf(D_80011E20);
        return -1;
    }
    slot = 0;
    found = 0;
    while (!found) {
        if ((gSsSeqOpenFlag & (1 << slot)) == 0U) {
            accessNum = slot;
            found = 1;
        }
        slot++;
    }
    gSsSeqOpenFlag |= 1 << accessNum;
    ret = initSeqTrack(accessNum, vab_id, seqData);
    SSFCALL.noteon = (sCb)seqHandleNoteOn;
    SSFCALL.programchange = (sCb)seqHandleProgramChange;
    SSFCALL.metaevent = (sCb)seqHandleTempo;
    SSFCALL.pitchbend = (sCb)seqHandlePitchBend;
    SSFCALL.control[CC_NUMBER] = (sCb)seqHandleControlChange;
    SSFCALL.control[CC_BANKCHANGE] = (sCb)seqHandleBankChange;
    SSFCALL.control[CC_MAINVOL] = (sCb)seqHandleMainVol;
    SSFCALL.control[CC_PANPOT] = (sCb)seqHandlePanpot;
    SSFCALL.control[CC_EXPRESSION] = (sCb)seqHandleExpression;
    SSFCALL.control[CC_DAMPER] = (sCb)seqHandleDamper;
    SSFCALL.control[CC_NRPN1] = (sCb)seqHandleNrpn1;
    SSFCALL.control[CC_NRPN2] = (sCb)seqHandleNrpn2;
    SSFCALL.control[CC_RPN1] = (sCb)seqHandleRpn1;
    SSFCALL.control[CC_RPN2] = (sCb)seqHandleRpnLsb;
    SSFCALL.control[CC_EXTERNAL] = (sCb)seqHandleExternal;
    SSFCALL.control[CC_RESETALL] = (sCb)seqHandleResetAll;
    SSFCALL.control[CC_DATAENTRY] = (sCb)SsSeqUpdateToneParam;
    SSFCALL.ccentry[DE_PRIORITY] = (sCb)seqHandleDePriority;
    SSFCALL.ccentry[DE_MODE] = (sCb)seqHandleDeMode;
    SSFCALL.ccentry[DE_LIMITL] = (sCb)seqHandleDeLimitL;
    SSFCALL.ccentry[DE_LIMITH] = (sCb)seqHandleDeLimitH;
    SSFCALL.ccentry[DE_ADSR_AR_L] = (sCb)seqHandleDeAdsrArL;
    SSFCALL.ccentry[DE_ADSR_AR_E] = (sCb)seqHandleDeAdsrArE;
    SSFCALL.ccentry[DE_ADSR_DR] = (sCb)seqHandleDeAdsrDr;
    SSFCALL.ccentry[DE_ADSR_SL] = (sCb)seqHandleDeAdsrSl;
    SSFCALL.ccentry[DE_ADSR_SR_L] = (sCb)seqHandleDeAdsrSrL;
    SSFCALL.ccentry[DE_ADSR_SR_E] = (sCb)seqHandleDeAdsrSrE;
    SSFCALL.ccentry[DE_ADSR_RR_L] = (sCb)seqHandleDeAdsrRrL;
    SSFCALL.ccentry[DE_ADSR_RR_E] = (sCb)seqHandleDeAdsrRrE;
    SSFCALL.ccentry[DE_ADSR_SR] = (sCb)seqHandleDeAdsrSr;
    SSFCALL.ccentry[DE_VIB_TIME] = (sCb)seqHandleDeVibTime;
    SSFCALL.ccentry[DE_PORTA_DEPTH] = (sCb)seqHandleDePortaDepth;
    SSFCALL.ccentry[DE_REV_TYPE] = (sCb)seqHandleDeRevType;
    SSFCALL.ccentry[DE_REV_DEPTH] = (sCb)seqHandleDeRevDepth;
    SSFCALL.ccentry[DE_ECHO_FB] = (sCb)seqHandleDeEchoFb;
    SSFCALL.ccentry[DE_ECHO_DELAY] = (sCb)seqHandleDeEchoDelay;
    SSFCALL.ccentry[DE_DELAY] = (sCb)seqHandleDeDelay;
    if (ret == -1) {
        return -1;
    }
    return accessNum;
}
