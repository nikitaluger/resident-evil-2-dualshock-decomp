/* identical to func_8001CFBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800DBAAC[];

void func_8001CFBC(s32 Id) {
    u8 *p;
    u8 *end;

    end = D_800DBAAC;
    p = end - 0x2E80;
    do {
        p += 0x7C;
        if (*(u8 *) (p + 0x1D) == Id) {
            *(u8 *) (p + 1) = 0;
            *(u8 *) p = 0;
            *(s16 *) (p + 0x18) = 0;
        }
    } while (p != end);
}
