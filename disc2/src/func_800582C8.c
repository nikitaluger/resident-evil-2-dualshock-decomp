/* identical to func_800582F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_8009DD88[];
extern u8 D_8009DD89[];
extern u8 D_8009DD8A[];
extern u8 D_8009DD8B[];
extern u8 D_8009DD8C[];
extern u8 D_8009DD8D[];
extern u8 D_8009DD8E[];
extern u8 D_8009DD8F[];
extern u8 D_800CE2E4[];
extern u8 *D_800D8C7C;
extern u8 D_800D8C85;

void *func_800582C8(void *arg0) {
    u8 *var_a3;
    s32 temp_a2;
    s32 var_t1;
    s32 var_t2;
    s32 var_t4;
    u8 *var_a1;
    u8 *var_v0;

    var_v0 = *(u8 **)((u8 *)arg0 + 0x1C);
    var_t4 = var_v0[1];
    D_800D8C85 = var_t4;
    if (var_t4 != 0) {
        u8 **p = &D_800CE2E4;
        var_v0 = *p;
        var_a3 = var_v0;
        D_800D8C7C = var_a3;
        *p = var_a3 + (var_t4 * 0x548);
        do {
            var_t2 = 0;
loop_3:
            var_t1 = 2;
            do { temp_a2 = var_t2 * 8; } while (0);
            var_a1 = var_a3 + 0x31;
loop_4:
            do {
            do {
                u8 v;
                *(s32 *)var_a3 = 0x0C000000;
                *(s32 *)(var_a1 - 0x2D) = 0x3E808080;
                *(s8 *)(var_a1 - 0x25) = (s8)((D_8009DD88[temp_a2] * 0x7F) / 18);
                v = D_8009DD89[temp_a2];
                *(s32 *)(var_a1 - 0x21) = 0x808080;
                *(s8 *)(var_a1 - 0x24) = (s8)(v * 7);
                *(s8 *)(var_a1 - 0x19) = (s8)((D_8009DD8A[temp_a2] * 0x7F) / 18);
                v = D_8009DD8B[temp_a2];
                *(s32 *)(var_a1 - 0x15) = 0x808080;
                *(s8 *)(var_a1 - 0x18) = (s8)(v * 7);
                *(s8 *)(var_a1 - 0xD) = (s8)((D_8009DD8C[temp_a2] * 0x7F) / 18);
                v = D_8009DD8D[temp_a2];
                *(s32 *)(var_a1 - 9) = 0x808080;
                *(s8 *)(var_a1 - 0xC) = (s8)(v * 7);
                var_a3 += 0x34;
                *(s8 *)(var_a1 - 1) = (s8)((D_8009DD8E[temp_a2] * 0x7F) / 18);
                var_t1 -= 1;
                *(s8 *)(var_a1 + 0) = (s8)(D_8009DD8F[temp_a2] * 7);
                var_a1 += 0x34;
            } while (0);
            } while (0);
            if (var_t1 != 0) {
                goto loop_4;
            }
            var_t2 += 1;
            if (var_t2 < 0xD) {
                goto loop_3;
            }
            var_t4 -= 1;
        } while (var_t4 != 0);
        do { *(u8 **)((u8 *)arg0 + 0x1C) += 2; } while (0);
        return (void *)1;
    }
    return var_v0;
}
