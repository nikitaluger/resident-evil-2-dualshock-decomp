/* identical to func_80081218 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gSpuRegisterBase;
extern s32 gSpuReverbEnabled;
extern s32 gSpuReverbReserveWa;
extern s32 gSpuReverbOffsetAddr;
s32 spuIsReverbWorkAreaReserved(s32);

/* SPU reverb enable/disable: sets or clears the reverb enable bit (0x80) in SPU register 0x1AA based on wantEnable (0=disable, 1=enable), tracking state in gSpuReverbEnabled; skips re-check when wantEnable already equals gSpuReverbReserveWa. */ s32 spuSetReverbEnable(s32 wantEnable) {
    u8 *p;
u8 *__repair_phase_p;
    u16 v;

    if (wantEnable == 0) goto block_a;
    if (wantEnable == 1) goto block_b;
    goto end;

block_a:
    p = gSpuRegisterBase;
    v = *(u16 *)(p + 0x1AA);
    gSpuReverbEnabled = 0;
    v &= 0xFF7F;
    *(u16 *)(p + 0x1AA) = v;
    goto end;

block_b:
    if (gSpuReverbReserveWa == wantEnable) {
        goto enable;
    }
    if (spuIsReverbWorkAreaReserved(gSpuReverbOffsetAddr) == 0) {
        goto enable;
    }
    p = gSpuRegisterBase;
    v = *(u16 *)(p + 0x1AA);
    gSpuReverbEnabled = 0;
    v &= 0xFF7F;
    *(u16 *)(p + 0x1AA) = v;
    goto end;

enable:
    __repair_phase_p = gSpuRegisterBase;
    v = *(u16 *)(__repair_phase_p + 0x1AA);
    gSpuReverbEnabled = wantEnable;
    v |= 0x80;
    *(u16 *)(__repair_phase_p + 0x1AA) = v;
end:
    return gSpuReverbEnabled;
}
