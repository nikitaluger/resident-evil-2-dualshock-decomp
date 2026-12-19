void func_80097F30();
s32 func_80096570();
s32 func_80098640();
extern s32 D_800C39DC;
extern s32 D_800C39E0;
extern s32 D_800C39F0;
extern char D_800C39F4[];
extern void *D_800C3A34;
extern char D_800C4168[];

typedef struct {
    char pad0[0xA];
    s16 mA;
} Rec_func_80097E3C_D_800C3A34;

void func_80097E3C(s32 arg0) {
    s32 temp_v1;
    s32 var_a1;
    s32 var_v0;
    char *temp_s0;
    char *base4168;
    char *base39F4;
    s32 minus9;

    var_a1 = arg0;
    base4168 = D_800C4168;
    minus9 = -9;
    base39F4 = D_800C39F4;
loop:
    temp_s0 = (char *)((D_800C39DC * 0xF0) + (s32)base4168);
    if (var_a1 != minus9) {
        if (var_a1 == 0) {
            *(s32 *)(base39F4 + (D_800C39DC * 4)) = 0;
        } else {
            func_80098640(temp_s0, var_a1);
            func_80097F30(temp_s0);
        }
    }
    D_800C39E0 = 0;
    ((Rec_func_80097E3C_D_800C3A34 *) D_800C3A34)->mA = 0;
    temp_v1 = D_800C39DC + 1;
    D_800C39DC = temp_v1;
    if (D_800C39F0 >= temp_v1) {
        var_v0 = func_80096570((char *)((temp_v1 * 0xF0) + (s32)base4168));
    } else {
        var_v0 = 1;
    }
    var_a1 = 0xFFFF;
    if (var_v0 == 0) {
        goto loop;
    }
}
