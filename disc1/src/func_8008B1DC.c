/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 cdIssueCommandSync();
void func_800883A4();
void CdMemcpy();

extern u8 cdStatus[];
extern u8 *D_800AD244;
extern s32 D_800AD260;
extern u8 D_800AD264;
extern u8 D_800AD26F;

s32 func_8008B1DC(u8 arg0, u8 *arg1) {
    u8 *p;
    u8 *q;

    func_800883A4();
    p = cdStatus;
    *p = arg0;
    if (arg1 != 0) {
        q = p + 1;
        CdMemcpy(q, arg1);
        D_800AD244 = q;
    } else {
        D_800AD244 = 0;
    }
    D_800AD260 = 1;
    if (cdStatus[0] == 7) goto case7;
    if (cdStatus[0] == 8) goto case8;
    goto skip;

case7:
    if (D_800AD26F != 1) goto skip;
    goto reset;
case8:
    if (D_800AD26F == 1) goto skip;
reset:
    cdStatus[0] = 1;
    D_800AD244 = 0;
skip:
    if (cdIssueCommandSync(cdStatus[0], D_800AD244, 0, 1) != 0) {
        D_800AD260 = 0;
        return 0;
    }
    D_800AD264 = cdStatus[0];
    return 1;
}
