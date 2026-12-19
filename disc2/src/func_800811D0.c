/* identical to func_80081218 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800AB1D8;
extern s32 D_800AB248;
extern s32 D_800AB24C;
extern s32 D_800AB250;
s32 func_800793C4(s32);

s32 func_800811D0(s32 arg0) {
    u8 *p;
u8 *__repair_phase_p;
    u16 v;

    if (arg0 == 0) goto block_a;
    if (arg0 == 1) goto block_b;
    goto end;

block_a:
    p = D_800AB1D8;
    v = *(u16 *)(p + 0x1AA);
    D_800AB248 = 0;
    v &= 0xFF7F;
    *(u16 *)(p + 0x1AA) = v;
    goto end;

block_b:
    if (D_800AB24C == arg0) {
        goto enable;
    }
    if (func_800793C4(D_800AB250) == 0) {
        goto enable;
    }
    p = D_800AB1D8;
    v = *(u16 *)(p + 0x1AA);
    D_800AB248 = 0;
    v &= 0xFF7F;
    *(u16 *)(p + 0x1AA) = v;
    goto end;

enable:
    __repair_phase_p = D_800AB1D8;
    v = *(u16 *)(__repair_phase_p + 0x1AA);
    D_800AB248 = arg0;
    v |= 0x80;
    *(u16 *)(__repair_phase_p + 0x1AA) = v;
end:
    return D_800AB248;
}
