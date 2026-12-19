/* identical to func_80192410 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CFB2C;
extern u8 D_8019701E;
extern u8 D_8019701F;
void func_801952F0(void);
void func_80194928(u8);
void func_80194580(u8);
void func_80194258(u8, u8, s32, s32);

void func_80192428(void) {
    func_801952F0();
    if ((D_800CFB2C & 0x80000) || ((D_800CFB2C & 0x840) == 0x840)) {
        func_80194928(D_8019701F);
        func_80194258(2, 2, 0x21, 0);
    } else if (D_8019701E == 1) {
        func_80194580(D_8019701F);
        func_80194258(1, 1, 0x14, 0);
    } else {
        func_80194258(D_8019701F, D_8019701F, 0, 0);
    }
}
