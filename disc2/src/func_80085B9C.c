/* identical to func_80085BE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800796E0(s32);
void func_800826C8(s32);
s32 func_80085B44(s32);
u32 func_80085CFC(s32, u32);
extern u32 D_800ABB80;
extern s16 D_800ABB84;
extern u8 D_800DCC20[];
extern s32 D_800EAD58[];
extern s32 D_800EADA8[];

s32 func_80085B9C(s32 arg0, u32 arg1, s32 arg2) {
    s32 id;
    s32 cur;
    u32 remain;
    u32 amt;
    s32 result;
    s32 arg2copy;

    arg2copy = arg2;
    if ((u16)arg2 >= 0x11U) {
        func_800826C8(0);
        return -1;
    }
    id = (s16)arg2;
    if (D_800DCC20[id] != 2) {
        func_800826C8(0);
        return -1;
    }
    if (D_800ABB80 == 0) {
        D_800ABB84 = (s16)arg2copy;
        D_800ABB80 = D_800EAD58[id];
        func_800796E0(0);
        func_80085B44(D_800EADA8[id]);
    }
    cur = D_800ABB84;
    if (cur != id) {
        func_800826C8(0);
        return -1;
    }
    amt = arg1;
    if (D_800ABB80 < amt) {
        amt = D_800ABB80;
    }
    func_800826C8(1);
    func_80085CFC(arg0, amt);
    remain = D_800ABB80 - amt;
    D_800ABB80 = remain;
    result = -2;
    if (remain) return result;
        result = cur;
        D_800ABB84 = -1;
        D_800ABB80 = 0;
        D_800DCC20[result] = 1;
    
    return result;
}
