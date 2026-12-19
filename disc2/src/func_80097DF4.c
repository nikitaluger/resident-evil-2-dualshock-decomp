/* identical to func_80097E3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_80097EE8();
s32 func_80096528();
s32 func_800985F8();
extern s32 D_800C3998;
extern s32 D_800C399C;
extern s32 D_800C39AC;
extern char D_800C39B0[];
extern void *D_800C39F0;
extern char D_800C4120[];

typedef struct {
    char pad0[0xA];
    s16 mA;
} Rec_func_80097E3C_D_800C3A34;

void func_80097DF4(s32 arg0) {
    s32 temp_v1;
    s32 var_a1;
    s32 var_v0;
    char *temp_s0;
    char *base4168;
    char *base39F4;
    s32 minus9;

    var_a1 = arg0;
    base4168 = D_800C4120;
    minus9 = -9;
    base39F4 = D_800C39B0;
loop:
    temp_s0 = (char *)((D_800C3998 * 0xF0) + (s32)base4168);
    if (var_a1 != minus9) {
        if (var_a1 == 0) {
            *(s32 *)(base39F4 + (D_800C3998 * 4)) = 0;
        } else {
            func_800985F8(temp_s0, var_a1);
            func_80097EE8(temp_s0);
        }
    }
    D_800C399C = 0;
    ((Rec_func_80097E3C_D_800C3A34 *) D_800C39F0)->mA = 0;
    temp_v1 = D_800C3998 + 1;
    D_800C3998 = temp_v1;
    if (D_800C39AC >= temp_v1) {
        var_v0 = func_80096528((char *)((temp_v1 * 0xF0) + (s32)base4168));
    } else {
        var_v0 = 1;
    }
    var_a1 = 0xFFFF;
    if (var_v0 == 0) {
        goto loop;
    }
}
