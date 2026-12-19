/* identical to func_800791F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_800792A4();
void func_8008603C();
s32 func_80078618();
s32 func_80078F64();
extern s32 D_800AB1F4;
extern s32 D_800AB240;
extern s32 D_800AB244;
extern s32 D_800AB248;
extern s32 D_800AB24C;
extern s32 D_800AB250;
extern s32 D_800AB258;
extern s16 D_800AB25C;
extern s16 D_800AB25E;
extern s32 D_800AB260;
extern s32 D_800AB264;
extern s32 D_800AB268;
extern s32 D_800AB26C;
extern s16 D_800AB29E;
extern s32 D_800AB6A0;
extern s32 D_800AB6A8;
extern s32 D_800AB6AC;
extern s32 D_800AB6B0;
extern s32 D_800AB6B4;

void func_800791AC(s32 arg0) {
    char *var_v0;
    s32 var_v1;
    u16 val;

    func_8008603C();
    func_80078618(arg0);
    val = 0xC000;
    if (arg0 == 0) {
        var_v1 = 0x17;
        var_v0 = &D_800AB29E;
        do {
            *(u16 *)var_v0 = val;
            var_v0 -= 2;
        } while (--var_v1 >= 0);
    }
    func_800792A4();
    D_800AB248 = 0;
    D_800AB24C = 0;
    D_800AB258 = 0;
    D_800AB25C = 0;
    D_800AB25E = 0;
    D_800AB260 = 0;
    D_800AB250 = D_800AB6B4;
    D_800AB264 = 0;
    func_80078F64(0xD1, D_800AB6B4, 0);
    D_800AB6A8 = 0;
    D_800AB6AC = 0;
    D_800AB6B0 = 0;
    D_800AB244 = 0;
    D_800AB1F4 = 0;
    D_800AB240 = 0;
    D_800AB26C = 0;
    D_800AB268 = 0;
    D_800AB6A0 = 0;
}
