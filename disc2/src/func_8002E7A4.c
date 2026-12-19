/* identical to func_8002E788 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { u8 b[8]; } B8;

void func_8002E7A4(void *arg0) {
    u8 *var_t1;
    u8 *var_t0;
    u8 *var_a2;
    u8 *var_a3;
    s32 var_t2;
    s32 t0v, t1v, t2v, t3v;

    var_t1 = *(u8 **)((u8 *)arg0 + 0x198);
    var_t0 = *(u8 **)((u8 *)arg0 + 0x1A4);
    var_t2 = *(u8 *)((u8 *)arg0 + 0x107);
    var_a3 = var_t0 + 0xA8;
    var_a2 = var_t1 + 0xA8;
    __repair_rows: {
        *(s32 *)var_t0 = *(s32 *)var_t1;

        t0v = ((s32 *)(var_a2 - 0x90))[0];
        t1v = ((s32 *)(var_a2 - 0x90))[1];
        t2v = ((s32 *)(var_a2 - 0x90))[2];
        t3v = ((s32 *)(var_a2 - 0x90))[3];
        ((s32 *)(var_a3 - 0x90))[0] = t0v;
        ((s32 *)(var_a3 - 0x90))[1] = t1v;
        ((s32 *)(var_a3 - 0x90))[2] = t2v;
        ((s32 *)(var_a3 - 0x90))[3] = t3v;

        t0v = ((s32 *)(var_a2 - 0x80))[0];
        t1v = ((s32 *)(var_a2 - 0x80))[1];
        t2v = ((s32 *)(var_a2 - 0x80))[2];
        t3v = ((s32 *)(var_a2 - 0x80))[3];
        ((s32 *)(var_a3 - 0x80))[0] = t0v;
        ((s32 *)(var_a3 - 0x80))[1] = t1v;
        ((s32 *)(var_a3 - 0x80))[2] = t2v;
        ((s32 *)(var_a3 - 0x80))[3] = t3v;

        t0v = ((s32 *)(var_a2 - 0x60))[0];
        t1v = ((s32 *)(var_a2 - 0x60))[1];
        t2v = ((s32 *)(var_a2 - 0x60))[2];
        t3v = ((s32 *)(var_a2 - 0x60))[3];
        ((s32 *)(var_a3 - 0x60))[0] = t0v;
        ((s32 *)(var_a3 - 0x60))[1] = t1v;
        ((s32 *)(var_a3 - 0x60))[2] = t2v;
        ((s32 *)(var_a3 - 0x60))[3] = t3v;

        t0v = ((s32 *)(var_a2 - 0x50))[0];
        t1v = ((s32 *)(var_a2 - 0x50))[1];
        t2v = ((s32 *)(var_a2 - 0x50))[2];
        t3v = ((s32 *)(var_a2 - 0x50))[3];
        ((s32 *)(var_a3 - 0x50))[0] = t0v;
        ((s32 *)(var_a3 - 0x50))[1] = t1v;
        ((s32 *)(var_a3 - 0x50))[2] = t2v;
        ((s32 *)(var_a3 - 0x50))[3] = t3v;

        *(s32 *)(var_a3 - 0x34) = *(s32 *)(var_a2 - 0x34);
        *(s32 *)(var_a3 - 0x14) = *(s32 *)(var_a2 - 0x14);

        *(u16 *)(var_a3 - 0x24) = *(u16 *)(var_a2 - 0x24);
        *(u8 *)(var_a3 - 0x2F) = *(u8 *)(var_a2 - 0x2F);
        *(u8 *)(var_a3 - 0x2E) = *(u8 *)(var_a2 - 0x2E);
        *(u16 *)(var_a3 - 0x22) = *(u16 *)(var_a2 - 0x22);

        *(B8 *)(var_a3 - 0x1C) = *(B8 *)(var_a2 - 0x1C);
        *(B8 *)(var_a3 - 0x2C) = *(B8 *)(var_a2 - 0x2C);
        *(B8 *)(var_a3 - 0x40) = *(B8 *)(var_a2 - 0x40);
        *(B8 *)(var_a3 - 0x70) = *(B8 *)(var_a2 - 0x70);

        *(s32 *)(var_a3 - 0x10) = *(s32 *)(var_a2 - 0x10);
        var_t1 += 0xAC;
        *(s32 *)(var_a3 - 0xC) = *(s32 *)(var_a2 - 0xC);
        var_t2--;
        *(s32 *)(var_a3 - 8) = *(s32 *)(var_a2 - 8);
        var_t0 += 0xAC;
        *(s32 *)(var_a3 - 4) = *(s32 *)(var_a2 - 4);
        t0v = *(s32 *)(var_a2);
        var_a2 += 0xAC;
        *(s32 *)(var_a3) = t0v;
        var_a3 += 0xAC;
    }
    if (var_t2 != 0) goto __repair_rows;
}
