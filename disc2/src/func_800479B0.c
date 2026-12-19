/* identical to func_800479D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
u32 func_8002959C(u8 *, u32, u32, u32);
s32 func_8006A23C(void);
s32 func_8005BA00(s32, void *);
s32 func_80069F54(s32);
extern s16 D_80011060[];
extern u16 D_800CE2BE;
extern s32 D_800CE2C8;
extern s32 D_800CFB2C;
extern s32 D_800D4684;
typedef struct { s16 h[5]; } T10;
void func_800479B0(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    s16 sp10[5];
    u16 idx;
    u16 *var_a1;
    s32 temp_v1;
    var_a1 = (u16 *)&D_80011060[0];
    *(T10 *)&sp10[0] = *(T10 *)&D_80011060[0];
    idx = *(u16 *)&arg0[0x154] >> 0xD;
    if (arg0[7] == 0) {
        arg0[7] = 1U;
        *(s32 *)&arg0[0x14C] = (s32) (sp10[idx] + 0x70000);
        *D_800CFBAE |= 0x18;
    }
    if (!(arg3 & 0x100)) {
        *(s16 *)&arg0[6] = 3;
        return;
    }
    temp_v1 = *(u16 *)&arg0[0x10E] & 0xFFF;
    if ((temp_v1 != 0xE) && (temp_v1 != 0x12)) {
        if (arg3 & 0x10) {
            if (!(*(u16 *)&arg0[0x154] & 0x8000)) {
                arg0[7] = 0U;
                *(u16 *)&arg0[0x154] = (u16) ((*(u16 *)&arg0[0x154] & 0x1FFF) | 0x8000);
                return;
            }
        }
        if (arg3 & 0x20) {
            if (!(*(u16 *)&arg0[0x154] & 0x2000)) {
                arg0[7] = 0U;
                *(u16 *)&arg0[0x154] = (u16) ((*(u16 *)&arg0[0x154] & 0x1FFF) | 0x2000);
                return;
            }
        }
        if (!(arg3 & 0x30) && !(*(u16 *)&arg0[0x154] & 0x4000)) {
            arg0[7] = 0U;
            *(u16 *)&arg0[0x154] = (u16) ((*(u16 *)&arg0[0x154] & 0x1FFF) | 0x4000);
            return;
        }
    }
    if (!(D_800D4684 & 1)) {
        if ((D_800CFB2C & 0x840) != 0x840) {
            if (D_800CE2BE & 4) {
                *(s16 *)&arg0[6] = 5;
            }
        }
    }
    if ((arg3 & 0x40) != 0) {
        if (func_80069F54(*(u16 *)&arg0[0x10E] & 0xFFF) != 0) {
            *(s16 *)&arg0[6] = 2;
            return;
        }
        if (D_800CE2C8 & 0x40) {
            if (func_8006A23C() != 0) {
                *(s16 *)&arg0[6] = 4;
            } else {
                func_8005BA00(0x01010001, arg0 + 0x38);
            }
        }
    }
    if (arg3 & 8) {
        *(u16 *)&arg0[0x76] = (u16) (*(u16 *)&arg0[0x76] - 0x40);
    }
    if (arg3 & 2) {
        *(u16 *)&arg0[0x76] = (u16) (*(u16 *)&arg0[0x76] + 0x40);
    }
    func_8002959C(arg0, arg1, arg2, 0x200U);
}
