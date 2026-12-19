s32 func_80098754(s32 arg0);
s32 func_80098774(void);
extern s32 D_800C39E0;
extern s32 *D_800C39FC;
extern u32 D_800CBC2C;
extern u32 D_800E8990;

typedef struct {
    u8 pad00[0x3C];
    u8 *ptr;
    u8 pad40[4];
    u8 field_44;
    u8 field_45;
    u8 pad46[0xE8 - 0x46];
    u8 field_E8;
} S80096A24Arg0;

typedef struct {
    volatile u8 field_0;
    u8 pad01[3];
    volatile u16 field_04;
    u8 pad06[0xE - 6];
    volatile s16 field_0E;
} S80096A24Pad;

extern S80096A24Pad *D_800C3A00;

s32 func_80096A24(S80096A24Arg0 *arg0, s32 arg1) {
    s16 var_s1;
    s32 temp_s2;
    s32 entry_val;
    s32 pad_val;
    u32 var_v1;

    var_s1 = 0x88;
    entry_val = *arg0->ptr;
    if ((entry_val >> 4) == 8 && arg0->field_44 >= 9) {
        var_s1 = 0x22;
    }
    do {
    } while ((D_800C3A00->field_04 & 2) == 0);
    func_80098754(0x190);
    temp_s2 = D_800C3A00->field_0 & 0xFF;
    if (arg0->field_44 != 0 || (temp_s2 >> 4) != 8) {
        D_800C3A00->field_0E = var_s1;
    } else {
        D_800C3A00->field_0E = 0x22;
    }
    if ((*D_800C39FC & 0x80) == 0) {
        for (;;) {
            var_v1 = *(volatile u16 *)0x1F801120 & 0xFFFF;
            if (var_v1 < D_800CBC2C) {
                if (*(volatile u16 *)0x1F801128 != 0) {
                    var_v1 += *(volatile u16 *)0x1F801128;
                } else {
                    var_v1 += 0x10000;
                }
            }
            if ((*(volatile u16 *)0x1F801124 & 0x200) != 0) {
                if ((u32)(var_v1 - D_800CBC2C) >= D_800E8990) {
                    return -2;
                }
            }
            if (((u32)(var_v1 - D_800CBC2C) >> 3) >= D_800E8990) {
                return -2;
            }
            if ((*D_800C39FC & 0x80) != 0) {
                break;
            }
        }
    }
    if (arg0->field_E8 != 8 && D_800C39E0 == 2) {
        func_80098754(0x3C);
        do {
        } while (func_80098774() == 0);
    }
    D_800C3A00->field_0 = arg1;
    arg0->field_45 += 1;
    if (arg0->field_44 != 0xFF) {
        *(arg0->ptr + arg0->field_44) = temp_s2;
    }
    arg0->field_44 += 1;
    return temp_s2;
}
