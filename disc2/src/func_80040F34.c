/* identical to func_80040F5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_8009DB00[];

typedef struct {
    s32 w[8];
} Blk;

void func_80040F34(u8 *arg0) {
    u8 *b = *(u8 **)(arg0 + 0x198);
    u8 *p = b + 0xAC0;
    u8 *q;

    *(Blk *)(b + 0xAD8) = *(Blk *)D_8009DB00;

    q = b + 0x764;
    if ((arg0[8] & 1) != 0 && arg0[8] < 0xA) {
        ((s32 *)(b + 0xD9C))[0] = -0xD6;
        ((s32 *)(b + 0xDA0))[0] = 0x188;
        ((s32 *)(b + 0xDA4))[0] = 0;
        p = b + 0xD70;
    } else if (arg0[8] == 0xE) {
        p += 0xAC;
        ((s32 *)(p + 0x2C))[0] = -0xD6;
        ((s32 *)(p + 0x30))[0] = 0x188;
        ((s32 *)(p + 0x34))[0] = 0;
    } else {
        ((s32 *)(p + 0x2C))[0] = -0xC5;
        ((s32 *)(p + 0x30))[0] = 0x18B;
        ((s32 *)(p + 0x34))[0] = -1;
    }
    ((s32 *)p)[0] = 1;
    ((s16 *)(p + 0x84))[0] = 0;
    p[0x79] = 0;
    p[0x7A] = 0;
    ((s16 *)(p + 0x86))[0] = 0;
    ((void **)(p + 0x74))[0] = q + 0x48;
    ((void **)(p + 0x94))[0] = q;
    ((s16 *)(p + 0x68))[0] = 0;
    ((s16 *)(p + 0x6A))[0] = 0;
    ((s16 *)(p + 0x6C))[0] = 0;
}
