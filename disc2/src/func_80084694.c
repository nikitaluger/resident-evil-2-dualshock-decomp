/* identical to func_800846DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D780C;
typedef struct {
    s16 f0;
    u8 pad[52];
} Slot_800CBCE0;

extern Slot_800CBCE0 D_800CBC98[];
extern u8 D_800D780C;
extern s16 D_800DCC02;
void func_80083648(s32 arg0);

void func_80084694(s16 arg0) {
    u8 var_s0;

    var_s0 = 0;
    if (D_800D780C != 0) {
        do {
            if (D_800CBC98[var_s0].f0 == arg0) {
                D_800DCC02 = var_s0;
                func_80083648(0);
            }
            var_s0 += 1;
        } while ((u32)(var_s0) < (u8)D_800D780C);
    }
}
