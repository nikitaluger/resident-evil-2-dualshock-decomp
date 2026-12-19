/* identical to func_800223F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80015FE8();                                /* extern */
s32 func_8001DD2C();                                /* extern */
extern void *D_800DCB88;

void func_800223F8(void) {
    s32 r;

    func_8001DD2C();
    *(s8 *) ((s8 *) D_800DCB88 + 0x1B) = 2;
    r = func_80015FE8();
    *(s16 *) ((s8 *) D_800DCB88 + 0x42) = (s16) ((r % 4) + 0xA);
}
