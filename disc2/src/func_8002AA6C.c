/* identical to func_8002AA6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8002ADDC(void);
void func_8002AB84(s32 arg0, s32 arg1);
void func_8002AC94(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002AE10(s32 arg0, s32 arg1);
extern u8 D_8009DAB0[];
extern u8 D_8009DAD0[];
extern s32 D_800CFB90;
extern struct { char pad[0xA]; s16 unkA; } *D_800DFBC8;
extern u8 D_800DFD23[];

void func_8002AA6C(u32 Amp) {
    u32 Idx;
    s32 i;
    s32 D1;
    s32 D2;
    s32 Ofs;

    D_800DFD23[0] = (D_800DFD23[0] + 1) & 0xF;
    Idx = D_800DFD23[0];
    Idx *= 2;

    if (Amp == 1) {
        D1 = D_8009DAB0[Idx];
        D2 = D_8009DAB0[Idx + 1];
    } else {
        D1 = D_8009DAD0[Idx];
        D2 = D_8009DAD0[Idx + 1];
    }

    if (D_800CFB90 & 2) {
        func_8002AB84(D1, D2);
        return;
    }

    Ofs = D_800DFBC8->unkA;

    func_8002AE10(0, 7);

    i = 0;
    do {
        func_8002AC94(i, -D1, D2, Ofs);
        i++;
    } while (i != 0xF0);
    func_8002ADDC();
}
