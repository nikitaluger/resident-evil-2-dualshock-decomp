/* identical to func_80076640 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void func_80027BEC(s32, s32, s32, s32);
extern void func_80027DBC(s32, s32, s32, s32);
extern void func_8002CEB0(s32 *, s32 *, s32 *);
extern void func_80076F40(void *);
extern void func_8008D67C(s32 *, s32 *, s32 *);
extern void func_8008DB0C(s32 *, s16 *, s16 *);
extern void func_8008DCEC(s32 *);
extern void func_8008DD1C(s32 *);
extern void func_8008DD4C(s32 *);
extern void func_8008DD7C(s32 *);
extern void func_8008E1AC(s16 *, s32 *);
extern s32 D_8009DB20[];
extern s32 D_8009DB40[];
extern s32 D_800AB1B0;
extern s32 D_800AB1B4;
extern s32 D_800AB1B8;
extern u8 D_800CE598[];
extern u8 D_800D5BAA;
extern s8 D_800D5BB9;
extern s16 D_800D5BD6;
extern u16 D_800D5BD8;
extern s32 D_800DCB60[];

void func_800765F8(s32 *arg0, s32 arg1, s32 arg2) {
    __typeof__(D_800D5BAA) mode;
    s32 sp10[8];
    s32 sp30[8];
    s16 sp50[4];
    s16 sp58[4];
    s32 *temp_s0;
    s32 *temp_s1;
    s16 temp_a2;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;

    if (arg1 != 0) {
        sp50[0] = 0;
        sp58[0] = 0;
        sp50[1] = 0;
        sp58[1] = 0;
        sp50[2] = 0;
        sp58[2] = 0;
        func_8008E1AC(sp58, sp10);
        func_8008DB0C(sp10, sp50, sp50);
        arg0[0xA] = (((sp50[0] + D_800AB1B0) - arg2) - 0x17);
        arg0[0xB] = ((sp50[1] + D_800AB1B4 + (arg2 * 0x3E)) - 0xDE);
        arg0[0xC] = (sp50[2] + D_800AB1B8 + 0xE9);
    } else {
        sp58[0] = 0;
        sp58[1] = 0;
        {
            s32 t1 = D_800D5BB9 * 0x555;
            s32 t2 = arg2 * 0x555;
            temp_a2 = D_800D5BD8 + (t1 - t2);
        }
        sp58[2] = temp_a2;
        func_8008E1AC(sp58, sp10);
        sp50[0] = 0x1AE;
        sp50[1] = 0;
        sp50[2] = 0;
        func_8008DB0C(sp10, sp50, sp50);
        arg0[0xA] = (sp50[0] + D_800AB1B0);
        arg0[0xB] = (sp50[1] + D_800AB1B4);
        arg0[0xC] = (sp50[2] + D_800AB1B8);
        do { do { mode = D_800D5BAA; } while (0); } while (0);
        if (mode == 8) {
            ((u16 *)arg0)[0x33] = ((u16 *)arg0)[0x33] + 0x26;
        }
        if (D_800D5BAA == 9) {
            ((u16 *)arg0)[0x33] = ((u16 *)arg0)[0x33] - 0x26;
        }
        if (D_800D5BAA == 0xB) {
            arg0[0xB] = arg0[0xB] + 0x26;
        }
        if (D_800D5BAA == 0xC) {
            arg0[0xB] = arg0[0xB] - 0x26;
        }
        if ((u8)D_800D5BAA < 9U) {
            temp_v1 = arg0[0xA];
            if (temp_v1 >= 0) {
                temp_v0 = temp_v1 - ((D_800D5BD6 + 2) * 2);
                arg0[0xA] = temp_v0;
                if (temp_v0 <= 0) {
                    arg0[0xA] = 0;
                    goto block_14;
                }
            } else {
block_14:
                temp_v1_2 = arg0[0xA] + ((D_800D5BD6 + 2) * 2);
                arg0[0xA] = temp_v1_2;
                if (temp_v1_2 >= 0) {
                    goto block_15;
                }
            }
        } else {
block_15:
            arg0[0xA] = 0;
        }
    }
    temp_s0 = arg0 + 5;
    func_8008E1AC((s16 *)(arg0 + 0x19), temp_s0);
    temp_s1 = arg0 + 0x11;
    func_8002CEB0((s32 *)arg0[0x1C], temp_s0, temp_s1);
    func_80076F40((void *)(arg0 + 0x16));
    func_8008DD4C(D_8009DB40);
    func_8008D67C(D_8009DB20, temp_s1, sp30);
    func_8008DD1C(sp30);
    func_8002CEB0(D_800DCB60, temp_s1, sp30);
    func_8008DCEC(sp30);
    func_8008DD7C(sp30);
    func_80027BEC(arg0[1], arg0[2] + (D_800CE598[0] * 0x28), arg0[0x1B], 0);
    func_80027DBC(arg0[3], arg0[4] + (D_800CE598[0] * 0x34), arg0[0x1B], 0);
}
