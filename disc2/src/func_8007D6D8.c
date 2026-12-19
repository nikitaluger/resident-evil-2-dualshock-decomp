/* identical to func_8007D720 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8007E0B4(s16, s16);
void func_8007D94C(s32, s32);
void func_8007DC6C(s32, s32);
void func_8007E018(s32, s32);
void func_8007E8CC(s32, s32);
void func_8007E92C(s32, s32);
void func_8007F0F0(s32, s32);
void func_80081ED8(void);
extern s32 D_800D7610;
extern u32 D_800DCB8C;
extern s32 D_800EA208;
extern s16 D_800EAD2A;
extern s16 D_800EAD30;

void func_8007D6D8(void) {
    s32 i;
    s32 *p;
    s32 *p2;
    s32 t1;
    s32 off;
    s32 t;
    s32 j;
    s32 idx;
    s32 i16;
    s32 pad[4];

    if (D_800D7610 != 1) {
        D_800D7610 = 1;
        i = 0;
        func_80081ED8();
        if (D_800EAD2A > 0) {
            p = &D_800EA208;
            do {
                if (D_800DCB8C & (1 << i)) {
                    j = 0;
                    if (D_800EAD30 > 0) {
                        p2 = p;
                        idx = i << 16;
                        i16 = idx >> 16;
                        t = 0;
                        off = 0;
                        do {
                            if (*(s32 *) (off + *p2 + 0x98) & 1) {
                                t1 = t >> 16;
                                func_8007E0B4(i16, (s16) t1);
                                if (*(s32 *) (off + *p2 + 0x98) & 0x10) {
                                    func_8007D94C(i16, t1);
                                }
                                if (*(s32 *) (off + *p2 + 0x98) & 0x20) {
                                    func_8007DC6C(i16, t1);
                                }
                                if (*(s32 *) (off + *p2 + 0x98) & 0x40) {
                                    func_8007F0F0(i16, t1);
                                }
                                if (*(s32 *) (off + *p2 + 0x98) & 0x80) {
                                    func_8007F0F0(i16, t1);
                                }
                            }
                            if (*(s32 *) (off + *p2 + 0x98) & 2) {
                                func_8007E018(idx >> 16, t >> 16);
                            }
                            if (*(s32 *) (off + *p2 + 0x98) & 8) {
                                func_8007E8CC(idx >> 16, t >> 16);
                            }
                            if (*(s32 *) (off + *p2 + 0x98) & 4) {
                                func_8007E92C(idx >> 16, t >> 16);
                                *(s32 *) (off + *p2 + 0x98) = 0;
                            }
                            t += 0x10000;
                            off += 176;
                            j += 1;
                        } while (j < D_800EAD30);
                    }
                }
                p += 1;
                i += 1;
            } while (i < D_800EAD2A);
        }
        D_800D7610 = 0;
    }
}
