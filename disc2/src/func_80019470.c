/* identical to func_80019470 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct Blk32 {
    s32 w[8];
} Blk32;
typedef struct S94_Top {
    u8 pad[0x24];
    s32 f24;
} S94_Top;
typedef struct S94_Arg {
    u8 pad0[0x198];
    void *f198;
    u8 pad19C[0x1A4 - 0x19C];
    void *f1A4;
} S94_Arg;
extern S94_Top *D_800CE2DC;
extern s32 D_800CFB90;
extern u8 D_800CFB35;
extern s16 D_800D47D8;
extern u8 D_8009AD78[];
extern Blk32 D_800DCB60;
extern Blk32 D_800E2A48;

void func_800197F4(S94_Arg *arg0, void *arg1, u8 *arg2);
void func_80019CD0(S94_Arg *arg0, void *arg1);
void func_8002E7A4(S94_Arg *arg0);
s32 func_8002EA5C(s32 arg0, u8 arg1, void *arg2);

void func_80019470(S94_Arg *arg0) {
    Blk32 saved;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = arg0->f198;
    func_800197F4(arg0, temp_s0, D_8009AD78);
    func_80019CD0(arg0, temp_s0);
    if ((D_800CFB90 & 0x10000) && ((D_800CFB35 == 2) || (func_8002EA5C(D_800CE2DC->f24 + (D_800D47D8 << 5), D_800CFB35, (u8 *)arg0 + 0x38) != 0))) {
        func_8002E7A4(arg0);
        temp_s1 = arg0->f198;
        arg0->f198 = arg0->f1A4;
        func_800197F4(arg0, temp_s0, D_8009AD78);
        saved = D_800DCB60;
        D_800DCB60 = D_800E2A48;
        func_80019CD0(arg0, arg0->f198);
        D_800DCB60 = saved;
        arg0->f198 = temp_s1;
    }
}
