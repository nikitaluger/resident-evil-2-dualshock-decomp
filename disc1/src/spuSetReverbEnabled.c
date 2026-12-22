extern u8 *spuRegs;
extern s32 gSpuReverbEnabled;
extern s32 gSpuReverbState;
extern s32 revWorkAreaStart;
s32 spuCheckAddressInUse(s32);

/**
 * Enables or disables SPU reverb by setting/clearing the SPUCNT reverb-enable
 * bit when the reverb work area is valid. Returns the resulting reverb state.
 */
s32 spuSetReverbEnabled(s32 mode) {
    u8 *p;
u8 *__repair_phase_p;
    u16 v;

    if (mode == 0) goto block_a;
    if (mode == 1) goto block_b;
    goto end;

block_a:
    p = spuRegs;
    v = *(u16 *)(p + 0x1AA);
    gSpuReverbEnabled = 0;
    v &= 0xFF7F;
    *(u16 *)(p + 0x1AA) = v;
    goto end;

block_b:
    if (gSpuReverbState == mode) {
        goto enable;
    }
    if (spuCheckAddressInUse(revWorkAreaStart) == 0) {
        goto enable;
    }
    p = spuRegs;
    v = *(u16 *)(p + 0x1AA);
    gSpuReverbEnabled = 0;
    v &= 0xFF7F;
    *(u16 *)(p + 0x1AA) = v;
    goto end;

enable:
    __repair_phase_p = spuRegs;
    v = *(u16 *)(__repair_phase_p + 0x1AA);
    gSpuReverbEnabled = mode;
    v |= 0x80;
    *(u16 *)(__repair_phase_p + 0x1AA) = v;
end:
    return gSpuReverbEnabled;
}
