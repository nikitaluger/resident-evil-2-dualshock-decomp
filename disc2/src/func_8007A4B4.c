/* identical to func_8007A4FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned long u_long; typedef unsigned char u_char; typedef void (*sCb)();
typedef struct { sCb noteon, programchange, pitchbend, metaevent; sCb control[13]; sCb ccentry[20]; } _SsFCALL;
extern u8 D_800CBBF0;
#define SSFCALL (*(_SsFCALL *)&D_800CBBF0)
extern s32 D_800DCB8C;
extern char D_80011E20[];
extern void func_8009884C();
extern s16 func_8007C6A0();
extern void func_8007C4AC();
extern void func_8007C580();
extern void func_8007C2DC();
extern void func_8007BFF4();
extern void func_8007C0A4();
extern void func_8007A7D4();
extern void func_8007AC74();
extern void func_8007AD44();
extern void func_8007AE0C();
extern void func_8007AEF4();
extern void func_8007B024();
extern void func_8007B154();
extern void func_8007B288();
extern void func_8007B2F8();
extern void func_8007B368();
extern void func_8007B424();
extern void func_8007B4B4();
extern void func_8007B570();
extern void func_8007B600();
extern void func_8007B690();
extern void func_8007B840();
extern void func_8007B8F8();
extern void func_8007B9A8();
extern void func_8007BA58();
extern void func_8007BB0C();
extern void func_8007BBC4();
extern void func_8007BC78();
extern void func_8007BD20();
extern void func_8007BDFC();
extern void func_8007BE9C();
extern void func_8007BF3C();
extern void func_8007BF60();
extern void func_8007BF88();
extern void func_8007BFAC();
extern void func_8007BFD0();
extern void func_8007A84C();
extern void func_8007AF9C();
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


s16 func_8007A4B4(u_long* addr, short vab_id) {
    short bit;
    short flag;
    short ret;
    unsigned char exit_loop;
    u8* seq;

    flag = 0;
    seq = (u8*)addr;
    if (D_800DCB8C == -1) {
        func_8009884C(D_80011E20);
        return -1;
    }
    bit = 0;
    exit_loop = 0;
    while (!exit_loop) {
        if ((D_800DCB8C & (1 << bit)) == 0U) {
            flag = bit;
            exit_loop = 1;
        }
        bit++;
    }
    D_800DCB8C |= 1 << flag;
    ret = func_8007C6A0(flag, vab_id, seq);
    SSFCALL.noteon = (sCb)func_8007C4AC;
    SSFCALL.programchange = (sCb)func_8007C580;
    SSFCALL.metaevent = (sCb)func_8007C2DC;
    SSFCALL.pitchbend = (sCb)func_8007BFF4;
    SSFCALL.control[CC_NUMBER] = (sCb)func_8007C0A4;
    SSFCALL.control[CC_BANKCHANGE] = (sCb)func_8007A7D4;
    SSFCALL.control[CC_MAINVOL] = (sCb)func_8007AC74;
    SSFCALL.control[CC_PANPOT] = (sCb)func_8007AD44;
    SSFCALL.control[CC_EXPRESSION] = (sCb)func_8007AE0C;
    SSFCALL.control[CC_DAMPER] = (sCb)func_8007AEF4;
    SSFCALL.control[CC_NRPN1] = (sCb)func_8007B024;
    SSFCALL.control[CC_NRPN2] = (sCb)func_8007B154;
    SSFCALL.control[CC_RPN1] = (sCb)func_8007B288;
    SSFCALL.control[CC_RPN2] = (sCb)func_8007B2F8;
    SSFCALL.control[CC_EXTERNAL] = (sCb)func_8007AF9C;
    SSFCALL.control[CC_RESETALL] = (sCb)func_8007B368;
    SSFCALL.control[CC_DATAENTRY] = (sCb)func_8007A84C;
    SSFCALL.ccentry[DE_PRIORITY] = (sCb)func_8007B424;
    SSFCALL.ccentry[DE_MODE] = (sCb)func_8007B4B4;
    SSFCALL.ccentry[DE_LIMITL] = (sCb)func_8007B570;
    SSFCALL.ccentry[DE_LIMITH] = (sCb)func_8007B600;
    SSFCALL.ccentry[DE_ADSR_AR_L] = (sCb)func_8007B690;
    SSFCALL.ccentry[DE_ADSR_AR_E] = (sCb)func_8007B840;
    SSFCALL.ccentry[DE_ADSR_DR] = (sCb)func_8007B8F8;
    SSFCALL.ccentry[DE_ADSR_SL] = (sCb)func_8007B9A8;
    SSFCALL.ccentry[DE_ADSR_SR_L] = (sCb)func_8007BA58;
    SSFCALL.ccentry[DE_ADSR_SR_E] = (sCb)func_8007BB0C;
    SSFCALL.ccentry[DE_ADSR_RR_L] = (sCb)func_8007BBC4;
    SSFCALL.ccentry[DE_ADSR_RR_E] = (sCb)func_8007BC78;
    SSFCALL.ccentry[DE_ADSR_SR] = (sCb)func_8007BD20;
    SSFCALL.ccentry[DE_VIB_TIME] = (sCb)func_8007BDFC;
    SSFCALL.ccentry[DE_PORTA_DEPTH] = (sCb)func_8007BE9C;
    SSFCALL.ccentry[DE_REV_TYPE] = (sCb)func_8007BF3C;
    SSFCALL.ccentry[DE_REV_DEPTH] = (sCb)func_8007BF60;
    SSFCALL.ccentry[DE_ECHO_FB] = (sCb)func_8007BF88;
    SSFCALL.ccentry[DE_ECHO_DELAY] = (sCb)func_8007BFAC;
    SSFCALL.ccentry[DE_DELAY] = (sCb)func_8007BFD0;
    if (ret == -1) {
        return -1;
    }
    return flag;
}
