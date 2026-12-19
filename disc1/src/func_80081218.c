extern u8 *spuRegs;
extern s32 D_800AB28C;
extern s32 D_800AB290;
extern s32 revWorkAreaStart;
s32 spuCheckAddressInUse(s32);

s32 func_80081218(s32 arg0) {
    u8 *p;
u8 *__repair_phase_p;
    u16 v;

    if (arg0 == 0) goto block_a;
    if (arg0 == 1) goto block_b;
    goto end;

block_a:
    p = spuRegs;
    v = *(u16 *)(p + 0x1AA);
    D_800AB28C = 0;
    v &= 0xFF7F;
    *(u16 *)(p + 0x1AA) = v;
    goto end;

block_b:
    if (D_800AB290 == arg0) {
        goto enable;
    }
    if (spuCheckAddressInUse(revWorkAreaStart) == 0) {
        goto enable;
    }
    p = spuRegs;
    v = *(u16 *)(p + 0x1AA);
    D_800AB28C = 0;
    v &= 0xFF7F;
    *(u16 *)(p + 0x1AA) = v;
    goto end;

enable:
    __repair_phase_p = spuRegs;
    v = *(u16 *)(__repair_phase_p + 0x1AA);
    D_800AB28C = arg0;
    v |= 0x80;
    *(u16 *)(__repair_phase_p + 0x1AA) = v;
end:
    return D_800AB28C;
}
