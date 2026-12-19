extern u8 gStatus[];
extern u8 *D_800A9E20[];
extern u8 D_800A9E1F;
typedef struct { u8 f0; u8 pad[3]; } Row_D_800D4A3C;
extern Row_D_800D4A3C D_800D4A3C[];

u32 func_800695B0(void) {
    u8 *pSt;
    u8 *im_data;
    u32 id_m;
    u32 id_s;
    register u32 mix_max;
    register u32 ctr;

    pSt = gStatus;
    id_m = D_800D4A3C[pSt[0x0C]].f0;
    id_s = D_800D4A3C[pSt[0x0D]].f0;
    ctr = 0;
    if ((pSt[0x0D] != pSt[0x0C]) && (id_s != 0) && (*(u8 *)((u8 *)&D_800A9E1F + id_m * 8) != 0)) {
        im_data = *(u8 **)((u8 *)D_800A9E20 + id_m * 8);
        mix_max = *(u8 *)((u8 *)&D_800A9E1F + id_m * 8);
        do {
            if (im_data[0] == id_s) {
                goto found;
            }
            ctr++;
            im_data += 4;
        } while (ctr < mix_max);
    }
    return 0;
found:
    pSt[0x26] = im_data[2];
    pSt[0x27] = im_data[3];
    return im_data[1];
}
