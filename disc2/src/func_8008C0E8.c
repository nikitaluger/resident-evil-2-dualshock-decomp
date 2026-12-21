/* identical to func_8008C130 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void CdIssueCommand(s32, s32, s32, s32);

void func_8008C0E8(s32 arg0, s32 arg1) {
    CdIssueCommand(arg0 & 0xFF, arg1, 0, 0);
}
