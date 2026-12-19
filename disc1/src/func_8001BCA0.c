extern u8 espEffectIds[];
extern s32 *pEspdt[];
extern s32 *D_800D4E18[];

u8 func_8001BCA0(u8 *ptr8, s32 *ptr32, u32 addr, u32 type) {
    u32 D0;
    u32 D1;
    u32 id;
    u32 cnt0;
    u32 addres;

    cnt0 = 0;
    while (cnt0 < 8) {
        id = espEffectIds[cnt0 + type] = ptr8[cnt0];

        if (id == 0xFF) {
            break;
        }

        addres = *(ptr32 - cnt0);
        cnt0++;

        addres += addr;

        pEspdt[id] = (s32 *)addres;
        D0 = *(u32 *)addres;
        D1 = D0 >> 16;
        D0 &= 0xFFFF;
        addres += (D0 * 2 + D1 + 2) * 4;
        D_800D4E18[id] = (s32 *)addres;
    }

    return cnt0;
}
