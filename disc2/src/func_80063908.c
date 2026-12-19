/* identical to func_80063930 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80015714(void *, s32, s32);
void func_8001569C(void *, s32, s32);
extern s16 D_800CFC26[];

void func_80063908(void *arg0) {
    if (func_80015714(arg0, D_800CFC26[0] + 0x800, 0x50) == 0) {
        *(s32 *)((s8 *)arg0 + 4) = 1;
        return;
    }
    func_8001569C(arg0, D_800CFC26[0] + 0x800, 0xA0);
}
