/* identical to func_800815D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800816CC(s16 arg0, s16 *arg1, s16 *arg2);

s16 func_80081590(s16 voice, s16 *voll, s16 *volr) {
    s16 l;
    s16 r;

    if (voice >= 0 && voice < 0x18) {
        func_800816CC(voice, &l, &r);
        *voll = l / 129;
        *volr = r / 129;
        return 0;
    }
    return -1;
}
