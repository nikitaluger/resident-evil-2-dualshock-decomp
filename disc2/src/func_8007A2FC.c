/* identical to func_8007A344 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
static __inline__ int __repair_inline(s32 a, s32 b) { return a > b; }
extern u16 D_800AB9B4;
extern u16 D_800AB9C4;
extern s32 D_800D7610;
extern s32 D_800DCB8C;
extern s32 D_800EA1E0;
extern s32 D_800EA288;
void func_80082354(s32 arg0, s32 arg1, u16 *arg2, u16 *arg3);

void func_8007A2FC(void) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
s32 __repair_phase_var_a1;
    s32 *var_v1_3;
    
    s32 *var_v0;
    register s32 var_a1_2;
    s32 var_a0_3;
    u16 *var_a2;
    u16 *var_a2_2;
    u16 *var_a3;
    u16 *var_v1;
    u16 *var_v1_2;
    u16 temp_v0;
    u16 temp_v0_2;

    var_a2 = (u16 *)0x1F801C00;
    var_a0 = 0;
    var_a3 = &D_800AB9B4;
    do {
        __repair_phase_var_a1 = 0;
        var_v1 = var_a3;
loop_2:
        temp_v0 = *var_v1;
        var_v1 += 1;
        __repair_phase_var_a1 += 1;
        *var_a2 = temp_v0;
        var_a2 += 1;
        if (__repair_inline(8, __repair_phase_var_a1)) {
            goto loop_2;
        }
        var_a0 += 1;
    } while (__repair_inline(0x18, var_a0));
    var_a2_2 = (u16 *)0x1F801D80;
    var_a0_2 = 0;
    var_v1_2 = &D_800AB9C4;
    do {
        temp_v0_2 = *var_v1_2;
        var_v1_2 += 1;
        var_a0_2 += 1;
        *var_a2_2 = temp_v0_2;
        var_a2_2 += 1;
    } while (__repair_inline(0x10, var_a0_2));
    func_80082354(0x18, __repair_phase_var_a1, var_a2_2, var_a3);
    var_a1_2 = 0;
    do { do { do { var_v1_3 = &D_800EA288; } while (0); } while (0); } while (0);
    do {
        var_a1 = 0xF;
        do {
            var_v1_3[var_a1] = 0;
            var_a1 -= 1;
        } while (var_a1 >= 0);
        var_a1_2 += 1;
        do { do { do { var_v1_3 += 16; } while (0); } while (0); } while (0);
    } while (__repair_inline(0x20, var_a1_2));
    D_800EA1E0 = 0x3C;
    D_800EA1E0 = D_800EA1E0;
    D_800DCB8C = 0;
    D_800D7610 = 0;
}
