/* identical to func_8008C130 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void CdIssueCommand(s32, s32, s32, s32);

/**
 * Issues a CD command with the given parameter block and no completion callback or retry.
 */
void cdControl(s32 cmd, s32 param) {
    CdIssueCommand(cmd & 0xFF, param, 0, 0);
}
