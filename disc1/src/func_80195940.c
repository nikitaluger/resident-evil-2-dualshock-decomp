extern u8 gCbufId;
extern u8 D_80196A9C[];
extern s16 gTitleTileKido[];
extern s32 D_800CC228;

void addPrimToList(s32 arg0, void *arg1);
void func_800912AC(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_80195940(void) {
    u8 *base;
    s32 idx;
    u8 *q;
    u8 *p;
    s16 *s1;
    u8 col;
    u8 *temp;

    base = D_80196A9C;
    idx = gCbufId;
    temp = base + 0x20;
    q = temp;
    s1 = gTitleTileKido;
    col = *(u8 *)s1;
    idx *= 0x10;
    q += idx;
    p = base + idx;

    q[4] = col;
    q[5] = col;
    q[6] = col;
    p[4] = col;
    p[5] = col;
    p[6] = col;

    if (s1[0] > 0) {
        u8 *r;

        addPrimToList(D_800CC228 + 0x10, p);
        addPrimToList(D_800CC228 + 0x10, q);
        r = (u8 *)s1 + 0xA;
        func_800912AC(r + gCbufId * 12, 0, 0, 0xC8, 0);
        addPrimToList(D_800CC228 + 0x10, r + gCbufId * 12);
    }
}
