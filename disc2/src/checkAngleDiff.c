/* identical to func_80046F44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
int checkAngleDiff(int Tdir, int Pdir, int Add_dir, short *pDir) {
    int ang_diff;
    short new_dir;

    new_dir = (short) Tdir;
    ang_diff = (Add_dir + (Tdir - Pdir)) & 0xFFF;
    if (ang_diff < ((short) Add_dir << 1)) {
        *pDir = new_dir;
        return 0;
    }
    Pdir = Pdir - Add_dir;
    new_dir = (short) Pdir;
    if ((unsigned int) ang_diff < 0x801) {
        new_dir = (short) (Pdir + Add_dir * 2);
    }
    *pDir = new_dir;
    return 1;
}
