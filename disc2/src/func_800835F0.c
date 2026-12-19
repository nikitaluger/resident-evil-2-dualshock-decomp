/* identical to func_80083638 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800819B8(s32 arg0, s32 arg1);
extern char D_800CBC8C[];
extern char D_800CBCA5[];

void func_800835F0(u8 arg0) {
    s32 temp_v0;

    temp_v0 = arg0 * 0x36;
    *(u16 *)(D_800CBC8C + temp_v0) = 0;
    D_800CBCA5[temp_v0] = 0;
    func_800819B8(0, 0xFFFFFF);
}
