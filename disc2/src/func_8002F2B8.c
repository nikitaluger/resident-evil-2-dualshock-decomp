/* identical to func_8002F29C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 unk0;
    u8 pad4[4];
    u8 unk8;
} Ent;

extern void func_8002F418(s32 arg0, s32 arg1, s32 arg2, Ent *arg3);
extern u8 *D_800CE2DC;
extern Ent **D_800CE2EC;
extern Ent D_800CFDCC[];
extern Ent *D_800CFDD0;
extern Ent *D_800CFDD4[];

void func_8002F2B8(s32 arg0, s32 arg1, s32 arg2) {
    Ent *base = D_800CFDCC;
    Ent **var_s1;
    Ent *temp_s0;
    
    Ent *temp_s1;

    func_8002F418(arg0, arg1, arg2, *(Ent **)base);
    if (D_800CFDD0->unk0 & 1) {
        func_8002F418(arg0, arg1, arg2, D_800CFDD0);
    }
    temp_s0 = (Ent *)((u8 *)base + 0x510);
    temp_s1 = (Ent *)((u8 *)temp_s0 + ((u32)D_800CE2DC[2] * 0x1F8));
    if (temp_s0 < temp_s1) {
        do {
            if ((temp_s0->unk0 & 1) && (temp_s0->unk8 == 2)) {
                func_8002F418(arg0, arg1, arg2, temp_s0);
            }
            temp_s0 = (Ent *)((u8 *)temp_s0 + 0x1F8);
        } while (temp_s0 < temp_s1);
    }
    var_s1 = D_800CFDD4;
    if (D_800CE2EC != D_800CFDD4) {
        do {
            temp_s0 = *var_s1;
            if (temp_s0->unk0 & 1) {
                func_8002F418(arg0, arg1, arg2, temp_s0);
            }
            var_s1++;
        } while (var_s1 != D_800CE2EC);
    }
}
