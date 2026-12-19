/* identical to func_80028A24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008E1AC(s32, s32 *);
void func_8008DBBC(s32 *, s32 *);
void func_80027FF0(s32 *, s32 *, s32, s32 *);

void func_80028A24(u8 *arg0) {
    s32 sp10[3];
    u8 i;
    s32 *e;

    e = *(s32 **)(arg0 + 0x198);
    func_8008E1AC((s32)(arg0 + 0x74), (s32 *)(arg0 + 0x24));
    if (*(s32 *)arg0 & 0x800) {
        sp10[0] = *(s16 *)(arg0 + 0x176);
        sp10[1] = *(s16 *)(arg0 + 0x176);
        sp10[2] = *(s16 *)(arg0 + 0x176);
        func_8008DBBC((s32 *)(arg0 + 0x24), sp10);
    }
    i = *(u8 *)(arg0 + 0x107);
    do {
        func_80027FF0((s32 *)arg0, e, *e, e + 0x12);
        e += 0x2B;
    } while (--i);
}
