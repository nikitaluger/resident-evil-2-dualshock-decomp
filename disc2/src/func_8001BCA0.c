/* identical to func_8001BCA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800EAE00[];
extern s32 *D_800D4C90[];
extern s32 *D_800D4DD0[];

u8 func_8001BCA0(u8 *ptr8, s32 *ptr32, u32 addr, u32 type) {
    u32 D0;
    u32 D1;
    u32 id;
    u32 cnt0;
    u32 addres;

    cnt0 = 0;
    while (cnt0 < 8) {
        id = D_800EAE00[cnt0 + type] = ptr8[cnt0];

        if (id == 0xFF) {
            break;
        }

        addres = *(ptr32 - cnt0);
        cnt0++;

        addres += addr;

        D_800D4C90[id] = (s32 *)addres;
        D0 = *(u32 *)addres;
        D1 = D0 >> 16;
        D0 &= 0xFFFF;
        addres += (D0 * 2 + D1 + 2) * 4;
        D_800D4DD0[id] = (s32 *)addres;
    }

    return cnt0;
}
