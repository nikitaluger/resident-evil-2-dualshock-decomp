/* identical to func_80012F48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gStatusFlag[];
extern s8 gCdXaRtnNo;
void cdSetReadyCallback(s32 arg0);
s32 CdIssueCommand(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setSpuCdExtReverbMix(s32 arg0, s32 arg1, s32 arg2);
void func_80013B4C(s32 arg0);

void func_80012F48(void) {
    cdSetReadyCallback(0);
    while (CdIssueCommand(9, 0, 0, -1) == 0) {
    }
    gCdXaRtnNo = 0;
    (*(s32 *)((0 << 2) + (u8 *)gStatusFlag)) &= ~0x20;
    setSpuCdExtReverbMix(0, 0, 0);
    func_80013B4C(0);
}
