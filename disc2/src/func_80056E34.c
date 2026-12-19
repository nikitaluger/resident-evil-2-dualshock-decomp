/* identical to func_80056E5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80056E34(void *arg0) {
    s32 temp_t2;
    s16 temp_v1;
    s16 var_v0;
    s32 var_a3;
    s32 var_t0;
    s32 var_t1;
    u32 temp_a2;
    void *temp_a1;
    void *temp_t3;
    void *temp_v0;

    temp_a1 = *(void **)((s8 *)arg0 + 0x154);
    temp_a2 = *(u8 *)((s8 *)(*(void **)((s8 *)arg0 + 0x1C)) + 1);
    *(u8 *)((s8 *)temp_a1 + 0x1C0) = 0x80;
    temp_v0 = *(void **)((s8 *)arg0 + 0x1C);
    temp_t3 = (void *)((s8 *)(*(s32 *)((s8 *)temp_a1 + 0x198)) + 0x560);
    var_a3 = *(s16 *)((s8 *)temp_v0 + 2);
    var_t0 = *(s16 *)((s8 *)temp_v0 + 4);
    var_t1 = *(s16 *)((s8 *)temp_v0 + 6);
    temp_t2 = *(s16 *)((s8 *)temp_v0 + 8);
    switch (temp_a2) {
    case 0:
        *(u8 *)((s8 *)temp_a1 + 0x1C0) |= 0x12;
        break;
    case 1:
        *(u8 *)((s8 *)temp_a1 + 0x1C0) |= 0x4;
        break;
    case 2:
        *(u8 *)((s8 *)temp_a1 + 0x1C0) |= 0x8;
        break;
    case 3:
        *(u8 *)((s8 *)temp_a1 + 0x1C0) |= 0x2A;
        break;
    case 4:
        *(u8 *)((s8 *)temp_a1 + 0x1C0) |= 0x58;
        break;
    case 5:
        *(u8 *)((s8 *)temp_a1 + 0x1C0) |= 0x4;
        break;
    case 6:
        *(u8 *)((s8 *)temp_a1 + 0x1C0) = 0;
        break;
    }
    *(s16 *)((s8 *)temp_a1 + 0x170) = (s16)var_a3;
    *(s16 *)((s8 *)temp_a1 + 0x172) = (s16)var_t0;
    *(s16 *)((s8 *)temp_a1 + 0x174) = (s16)var_t1;
    if (temp_a2 == 5) {
        temp_v1 = *(s16 *)((s8 *)temp_a1 + 0x170);
        switch (temp_v1) {
        case 1:
            *(s16 *)((s8 *)temp_a1 + 0x170) = 0;
            break;
        case 2:
            *(s16 *)((s8 *)temp_a1 + 0x170) = 1;
            break;
        default:
            *(s16 *)((s8 *)temp_a1 + 0x170) = (s16) (*(u16 *)((s8 *)temp_a1 + 0x172) + 2);
            break;
        }
        *(s16 *)((s8 *)temp_a1 + 0x172) = -0x8000;
    }
    *(u8 *)((s8 *)temp_t3 + 0xA4) = (s8)temp_t2;
    *(u8 *)((s8 *)temp_t3 + 0xA5) = (s8)((u32)temp_t2 >> 8);
    *(void **)((s8 *)arg0 + 0x1C) = (s8 *)(*(void **)((s8 *)arg0 + 0x1C)) + 0xA;
    return 1;
}
