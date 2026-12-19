typedef struct {
    s32 unk0;
    u8 pad4[4];
    u8 unk8;
} Ent;

extern void mizuDivMain(s32 arg0, s32 arg1, s32 arg2, Ent *arg3);
extern u8 *pRoom;
extern Ent **D_800CE334;
extern Ent D_800CFE14[];
extern Ent *D_800CFE18;
extern Ent *D_800CFE1C[];

void func_8002F29C(s32 arg0, s32 arg1, s32 arg2) {
    Ent *base = D_800CFE14;
    Ent **var_s1;
    Ent *temp_s0;
    
    Ent *temp_s1;

    mizuDivMain(arg0, arg1, arg2, *(Ent **)base);
    if (D_800CFE18->unk0 & 1) {
        mizuDivMain(arg0, arg1, arg2, D_800CFE18);
    }
    temp_s0 = (Ent *)((u8 *)base + 0x510);
    temp_s1 = (Ent *)((u8 *)temp_s0 + ((u32)pRoom[2] * 0x1F8));
    if (temp_s0 < temp_s1) {
        do {
            if ((temp_s0->unk0 & 1) && (temp_s0->unk8 == 2)) {
                mizuDivMain(arg0, arg1, arg2, temp_s0);
            }
            temp_s0 = (Ent *)((u8 *)temp_s0 + 0x1F8);
        } while (temp_s0 < temp_s1);
    }
    var_s1 = D_800CFE1C;
    if (D_800CE334 != D_800CFE1C) {
        do {
            temp_s0 = *var_s1;
            if (temp_s0->unk0 & 1) {
                mizuDivMain(arg0, arg1, arg2, temp_s0);
            }
            var_s1++;
        } while (var_s1 != D_800CE334);
    }
}
