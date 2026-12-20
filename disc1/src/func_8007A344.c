static __inline__ int __repair_inline(s32 a, s32 b) { return a > b; }
extern u16 D_800AB9F8;
extern u16 D_800ABA08;
extern s32 gSndEvFlag;
extern s32 gSsSeqOpenFlag;
extern s32 gSeqTempo;
extern s32 gSeqNrpnHandler;
void initSpuVoices(s32 arg0, s32 arg1, u16 *arg2, u16 *arg3);

void func_8007A344(void) {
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
    var_a3 = &D_800AB9F8;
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
    var_v1_2 = &D_800ABA08;
    do {
        temp_v0_2 = *var_v1_2;
        var_v1_2 += 1;
        var_a0_2 += 1;
        *var_a2_2 = temp_v0_2;
        var_a2_2 += 1;
    } while (__repair_inline(0x10, var_a0_2));
    initSpuVoices(0x18, __repair_phase_var_a1, var_a2_2, var_a3);
    var_a1_2 = 0;
    do { do { do { var_v1_3 = &gSeqNrpnHandler; } while (0); } while (0); } while (0);
    do {
        var_a1 = 0xF;
        do {
            var_v1_3[var_a1] = 0;
            var_a1 -= 1;
        } while (var_a1 >= 0);
        var_a1_2 += 1;
        do { do { do { var_v1_3 += 16; } while (0); } while (0); } while (0);
    } while (__repair_inline(0x20, var_a1_2));
    gSeqTempo = 0x3C;
    gSeqTempo = gSeqTempo;
    gSsSeqOpenFlag = 0;
    gSndEvFlag = 0;
}
