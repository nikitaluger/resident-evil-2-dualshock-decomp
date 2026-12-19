/* identical to func_800901DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_80012538;
extern void *D_800B26B4;
extern void (*D_800B26B8)(s32 *arg0, s32 arg1);
extern u8 D_800B26BD[];
extern u8 D_800B26BE;
void func_8008609C(s32 arg0, s32 arg1);

u8 func_80090194(s32 arg0) {
    u8 temp_s2;

    temp_s2 = D_800B26BD[0];
    if (D_800B26BE >= 2) {
        D_800B26B8(&D_80012538, arg0);
    }
    if (arg0 != D_800B26BD[0]) {
        (*(void (**)(s32))((u8 *)D_800B26B4 + 0x34))(1);
        D_800B26BD[0] = arg0;
        func_8008609C(2, 0);
    }
    return temp_s2;
}
