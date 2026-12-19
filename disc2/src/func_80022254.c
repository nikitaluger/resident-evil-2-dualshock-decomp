/* identical to func_80022254 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s8 f00;
    u8 pad01[3];
    u16 f04;
    u16 f06;
    u8 pad08[0x10];
    s16 f18;
    s8 f1A;
    s8 f1B;
    u8 pad1C[0x26];
    s16 f42;
} Obj;

extern Obj *D_800DCB88;
s32 func_80015FE8(void);

void func_80022254(void) {
    s8 temp_v1;
    Obj *p;

    p = D_800DCB88;
    temp_v1 = p->f1B;
    if (temp_v1 == 1) goto case1;
    if (temp_v1 < 2) {
        if (temp_v1 == 0) goto case0;
        return;
    }
    if (temp_v1 == 2) goto case2;
    return;

case0:
    p->f00 = 0;
    p->f18 = 0;
    return;

case1:
    if (p->f42 != 0) {
        p->f42--;
        p->f04 = (u16)((p->f04 * 0x370) / 1000);
        p->f06 = (u16)((p->f06 * 0x320) / 1000);
        return;
    }
    p->f1B = 0;
    return;

case2:
    if (p->f42 != 0) {
        p->f42--;
        p->f04 = (u16)((p->f04 * 0x3F2) / 1000);
        p->f06 = (u16)((p->f06 * 0x3EF) / 1000);
        return;
    }
    p->f1B = 1;
    D_800DCB88->f42 = (s16)((func_80015FE8() % 2) + 2);
}
