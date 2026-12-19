/* identical to func_801C1F2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CFDCC;
extern u8 D_801C4317[];
s32 func_8008CC7C(s32 arg0);
s32 func_8008CD48(s32 arg0);

void func_801C1F2C(void) {
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;
    u32 var_v0;
    u32 var_s2;
    u8 *var_s0;
    s16 temp_v0_2;
    s16 temp_v1_3;
    u8 *pbase;
    u8 *pflag;

    pbase = (u8 *)(D_800CFDCC + 0x76);
    for (var_s2 = 0; var_s2 < 4U; var_s2++) {
        var_s0 = pbase + var_s2 * 0x248;
        temp_v0 = *(u32 *)(var_s0 + 0x17A);
        temp_v1 = *(u32 *)(var_s0 + 0x17E);
        if (temp_v0 == temp_v1) {
            if (temp_v1 == 0x1000) {
                *(u32 *)(var_s0 + 0x17A) = 0;
                *(u32 *)(var_s0 + 0x17E) = 0;
            }
            pflag = D_801C4317;
            *pflag &= 0xFE;
        } else {
            if ((temp_v0 >= 0xC00U) && (temp_v1 == 0)) {
                *(u32 *)(var_s0 + 0x17E) = 0x1000;
            }
            if ((*(u32 *)(var_s0 + 0x17A) == 0) && (*(u32 *)(var_s0 + 0x17E) >= 0xC00U)) {
                *(u32 *)(var_s0 + 0x17A) = 0x1000;
            }
            temp_v1_2 = *(u32 *)(var_s0 + 0x17A);
            var_v0 = (temp_v1_2 >= *(u32 *)(var_s0 + 0x17E)) ? (temp_v1_2 - 0x40) : (temp_v1_2 + 0x40);
            *(u32 *)(var_s0 + 0x17A) = var_v0;
            *(s32 *)(var_s0 - 0x3E) = (func_8008CC7C(*(volatile s32 *)(var_s0 + 0x17A)) * 0x8CA) >> 0xC;
            *(s32 *)(var_s0 - 0x36) = (func_8008CD48(*(volatile s32 *)(var_s0 + 0x17A)) * 0x8CA) >> 0xC;
        }
        temp_v0_2 = *(s16 *)(var_s0 + 0);
        temp_v1_3 = *(s16 *)(var_s0 + 0xE8);
        if (temp_v0_2 == temp_v1_3) {
            if (temp_v0_2 == 0x1000) {
                *(s16 *)(var_s0 + 0) = 0;
                *(s16 *)(var_s0 + 0xE8) = 0;
            }
            *(s16 *)(var_s0 + 0xD0) = 0;
        } else {
            if ((temp_v1_3 == 0) && (temp_v0_2 >= 0xBB9)) {
                *(s16 *)(var_s0 + 0xE8) = 0x1000;
            }
            if ((*(s16 *)(var_s0 + 0) == 0) && (*(s16 *)(var_s0 + 0xE8) >= 0xBB9)) {
                *(s16 *)(var_s0 + 0) = 0x1000;
            }
            if (*(s16 *)(var_s0 + 0xD0) == 0) {
                *(s16 *)(var_s0 + 0xD0) = (s16)((*(s16 *)(var_s0 + 0xE8) - *(s16 *)(var_s0 + 0)) / 16);
            }
            *(s16 *)(var_s0 + 0) = (s16)((u16)*(s16 *)(var_s0 + 0) + (u16)*(s16 *)(var_s0 + 0xD0));
        }
    }
}
