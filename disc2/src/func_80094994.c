/* identical to func_800949DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80094BEC(s32 *arg0, u32 arg1);

void func_80094994(s32 *arg0, s32 arg1) {
    if (arg1 & 1) {
        *arg0 &= 0xF7FFFFFF;
    } else {
        *arg0 |= 0x08000000;
    }
    if (arg1 & 2) {
        *arg0 |= 0x02000000;
    } else {
        *arg0 &= 0xFDFFFFFF;
    }
    func_80094BEC(arg0, (u32)(u16)*arg0);
}
