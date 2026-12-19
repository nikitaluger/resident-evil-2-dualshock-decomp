/* identical to func_801C2E90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CC1A0[];
extern s32 D_800CFB2C;
extern u8 D_801BFB40[];
extern u8 D_801BFB68[];
extern u8 D_801BFB90[];
extern u8 D_801BFBB8[];
extern u8 D_801BFBE0[];
extern u8 D_801BFC08[];
extern u8 D_801BFC30[];
extern u8 D_801BFC58[];
extern u8 D_801BFC30[];
extern u8 D_801BFCA8[];
extern u8 D_801BFC80[];
extern u8 D_801BFCD0[];
extern u8 D_801BFCF8[];
extern u8 D_801BFCFC[];
extern u8 D_801BFD00[];
extern u8 D_801BFD04[];
extern u8 D_801BFD08[];
extern u8 D_801C4324[];

void func_800769B8(u8 *arg0, u8 *arg1, s32 arg2);

void func_801C2E94(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p;
    u8 temp_s2;
    u8 *var_a1;
    u8 v;
    s32 tmp;

    temp_s2 = arg2 + 1;
    p = D_800CC1A0;
    if (D_800CFB2C & 0x01000000) {
        if (p[0x84C6] & 1) {
            func_800769B8(arg0, D_801BFB40, 0x26);
        } else {
            func_800769B8(arg0, D_801BFB68, 0x26);
        }
        if (p[0x84C6] == 0xB) {
            func_800769B8(arg0, D_801BFB90, 0x26);
        }
        if (p[0x84C6] == 0xE) {
            func_800769B8(arg0, D_801BFBB8, 0x26);
        }
        if (p[0x84C6] == 0x10) {
            func_800769B8(arg0, D_801BFBE0, 0x26);
        } else {
            arg0[0x1D] += p[0x8642];
        }
    } else {
        v = p[0x84C6];
        if ((u32)(u8)(v - 0xC) >= 2U) {
            if (*(s32 *)(p + 0x84D0) & 0x40000000) {
                if (v & 1) {
                    func_800769B8(arg0, D_801BFC08, 0x26);
                } else {
                    func_800769B8(arg0, D_801BFC30, 0x26);
                }
            } else {
                if (v & 1) {
                    func_800769B8(arg0, D_801BFC58, 0x26);
                } else {
                    func_800769B8(arg0, D_801BFC80, 0x26);
                }
            }
        } else if (v == 0xC) {
            func_800769B8(arg0, D_801BFCA8, 0x26);
        } else {
            func_800769B8(arg0, D_801BFCD0, 0x26);
        }
        goto block_23;
block_22:
        func_800769B8(arg0, var_a1, 0x26);
block_23:
    }

    if ((u8)temp_s2 >= 0xAU) {
        arg0[0xB] += ((u8)temp_s2 / 10);
    } else {
        func_800769B8(arg0 + 0xA, D_801BFCF8, 2);
    }
    if (*(s32 *)(p + 0x84D0) & 0x04000000) {
        func_800769B8(arg0 + 8, D_801BFCFC, 2);
    }
    if (*(s32 *)(p + 0x84D0) & 0x20000000) {
        func_800769B8(arg0 + 8, D_801BFD00, 2);
    }
    if (*(s32 *)(p + 0x84D0) & 2) {
        func_800769B8(arg0 + 8, D_801BFD04, 2);
    }
    if (*(s32 *)(p + 0x84D0) & 0x4000) {
        func_800769B8(arg0 + 8, D_801BFD08, 2);
    }
    arg0[0xD] += ((u8)temp_s2 % 10);
    arg0[0x21] += (*(u16 *)(p + 0x84DC) / 10);
    arg0[0x23] += (*(u16 *)(p + 0x84DC) % 10);
    tmp = p[0x84C7];
    func_800769B8(arg0 + 0x26, &D_801C4324[tmp * 0x1D], 0x1B);
}
