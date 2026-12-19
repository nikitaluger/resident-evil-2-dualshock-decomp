/* identical to func_8004362C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
typedef struct {
    s32 m0;
    s32 m4;
    s16 m8;
} S10;

extern S10 D_80011024;
extern u16 D_800CE2BE;
extern s32 D_800CE2C8;
extern s32 D_800CFB2C;
extern s32 D_800CFB90[];
extern s32 D_800D4684;
s32 func_8006A23C();

s32 func_80069F54(s32);
void func_8005BA00(s32, void *);

void func_80043604(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    S10 sp10;
    
    u32 Jtg_no;
    u16 *var_a1;
u16 *__repair_phase_var_a1;
    

    var_a1 = (u16 *)&D_80011024;
    {
        typedef struct { s16 h[5]; } _P10;
        *(_P10 *)&sp10 = *(_P10 *)var_a1;
    }
    Jtg_no = *(u16 *)(((u8 *)arg0) + 0x154) >> 13;
    if (((u8 *)arg0)[7] == 0) {
        ((u8 *)arg0)[7] = 1;
        __repair_phase_var_a1 = D_800CFBAE;
        *(s32 *)(((u8 *)arg0) + 0x14C) = (s32)(((s16 *)&sp10)[Jtg_no] + 0x70000);
        Jtg_no = *__repair_phase_var_a1 | 0x18;
        *__repair_phase_var_a1 = Jtg_no;
        if ((*(u16 *)(((u8 *)arg0) + 0x10E) & 0xFFF) == 1) {
            *__repair_phase_var_a1 = Jtg_no & 0xFFEF;
        }
    }
    if ((arg3 & 0x100) == 0) {
        *(s16 *)(((u8 *)arg0) + 6) = 3;
        return;
    }
    if ((*(u16 *)(((u8 *)arg0) + 0x10E) & 0xFFF) != 0x11) {
        if ((arg3 & 0x10) != 0) {
            if (!(*(u16 *)(((u8 *)arg0) + 0x154) & 0x8000)) {
                ((u8 *)arg0)[7] = 0;
                *(u16 *)(((u8 *)arg0) + 0x154) = (*(u16 *)(((u8 *)arg0) + 0x154) & 0x1FFF) | 0x8000;
                return;
            }
        }
        if ((arg3 & 0x20) != 0) {
            if (!(*(u16 *)(((u8 *)arg0) + 0x154) & 0x2000)) {
                ((u8 *)arg0)[7] = 0;
                *(u16 *)(((u8 *)arg0) + 0x154) = (*(u16 *)(((u8 *)arg0) + 0x154) & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (((arg3 & 0x30) == 0) && !(*(u16 *)(((u8 *)arg0) + 0x154) & 0x4000)) {
            ((u8 *)arg0)[7] = 0;
            *(u16 *)(((u8 *)arg0) + 0x154) = (*(u16 *)(((u8 *)arg0) + 0x154) & 0x1FFF) | 0x4000;
            return;
        }
    } else {
        D_800CFB90[0] |= 0x40000;
    }
    if (!(D_800D4684 & 1)) {
        if ((D_800CFB2C & 0x840) != 0x840) {
            if (D_800CE2BE & 4) {
                *(s16 *)(((u8 *)arg0) + 6) = 5;
            }
        }
    }
    if ((arg3 & 0x40) != 0) {
        if (func_80069F54(*(u16 *)(((u8 *)arg0) + 0x10E) & 0xFFF) != 0) {
            *(s16 *)(((u8 *)arg0) + 6) = 2;
            return;
        }
        if (D_800CE2C8 & 0x40) {
            if (func_8006A23C() != 0) {
                if ((u32)((*(u16 *)(((u8 *)arg0) + 0x10E) & 0xFFF) - 9) >= 3U) {
                    *(s16 *)(((u8 *)arg0) + 6) = 4;
                } else {
                    func_8005BA00(0x01010001, ((u8 *)arg0) + 0x38);
                }
            } else {
                func_8005BA00(0x01010001, ((u8 *)arg0) + 0x38);
            }
        }
    }
    if ((arg3 & 8) != 0) {
        *(u16 *)(((u8 *)arg0) + 0x76) = *(u16 *)(((u8 *)arg0) + 0x76) - 0x40;
    }
    if ((arg3 & 2) != 0) {
        *(u16 *)(((u8 *)arg0) + 0x76) = *(u16 *)(((u8 *)arg0) + 0x76) + 0x40;
    }
    func_8002959C(arg0, arg1, arg2, 0x200U);
}
