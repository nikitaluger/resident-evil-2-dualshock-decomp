/* identical to func_80068F9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800A938C;
extern u8 D_800A938D;
extern u8 D_800A938E;
extern u8 D_800CC1A0;
extern u8 D_800CE59A;
extern u8 D_800CE59B;
extern u8 D_800D4664;
extern u8 D_800D480C;
extern u8 D_800D5BA8;
extern u8 D_800D5BB0;
extern u8 D_800D5BB2;
void func_800772C4(void *arg0, s32 arg1);
void func_800772EC(void *arg0, s32 arg1);
s32 func_80077318(void *arg0, s32 arg1);
void func_80068F9C(s32 arg0) {
    u8 *base;
    u8 *ptr;
u8 *__repair_phase_ptr;
    u8 *p5;
    u32 i;
    s32 a2;
    s32 k;
    u8 c;
    base = &D_800CC1A0;
    p5 = &D_800D5BA8;
    i = 0;
    if ((u32) (arg0 - 0xE) < 2U) {
        D_800CE59A = D_800D5BB0;
        D_800CE59B = D_800D4664;
        func_800772C4(&D_800D480C, 0x7FU);
        a2 = 0xB;
        if (arg0 == 0xE) {
            D_800D5BB2 = 3;
            D_800D5BB0 = 0;
            a2 = 0;
        } else {
            D_800D5BB2 = 0;
            D_800D5BB0 = 0x80;
        }
        base[0x84C4] = 8;
        for (; i < 11; i++) {
            ptr = base + i * 4;
            ptr[0x23FC] = ptr[0x8854];
            ptr[0x23FD] = ptr[0x8855];
            ptr[0x23FE] = ptr[0x8856];
            k = (a2 + i) * 3;
            ptr[0x8854] = *(&D_800A938C + k);
            ptr[0x8855] = *(&D_800A938D + k);
            ptr[0x8856] = *(&D_800A938E + k);
        }
    } else {
        if (func_80077318(&D_800D480C, 0x7FU) != 0) {
            for (; i < 10; i++) {
                __repair_phase_ptr = base + i * 4;
                __repair_phase_ptr[0x8854] = __repair_phase_ptr[0x23FC];
                __repair_phase_ptr[0x8855] = __repair_phase_ptr[0x23FD];
                __repair_phase_ptr[0x8856] = __repair_phase_ptr[0x23FE];
            }
            base[0x84C4] = base[0x23FB];
            c = base[0x23FA];
            p5[8] = c;
            if (c != 0x80) {
                p5[0xA] = *(base + (base[0x23FA] << 2) + 0x8854);
            } else {
                p5[0xA] = 0;
            }
            base[0x887C] = (arg0 & 1) ? 0x30 : 0x2F;
            base[0x887D] = 1;
            base[0x887E] = 0;
        }
        func_800772EC(&D_800D480C, 0x7FU);
    }
}
