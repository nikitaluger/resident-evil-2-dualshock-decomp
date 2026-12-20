extern s32 cdMode;
extern s32 D_800AD238[];
s32 issueCdCommand(s32 arg0, s32 arg1, s32 *arg2);

s32 dsCQIssue(s32 arg0, s32 arg1) {
    if (D_800AD238[10] == 0) {
        if (D_800AD238[0] != 0) {
            if (cdMode == 1) {
                D_800AD238[6] = 0x1F;
                cdMode = 2;
                D_800AD238[8] = 0xB;
                return issueCdCommand(arg0 & 0xFF, arg1, &D_800AD238[10]);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
